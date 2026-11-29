#include "log-highlighter.h"
#include "../config/LogPatterns.h"
#include "../external/Scintilla.h"

// ---------------------------------------------------------------------------
//  Indicator index layout
//
//  Notepad++ reserves index 8 (Smart Highlight) and uses 0-10 for built-ins.
//  Starting at 11 avoids all known conflicts.
//
//   11 .. (11 + LOG_RULE_COUNT  - 1) -> Log Type  (INDIC_TEXTFORE)
//   14 .. (14 + STEP_RULE_COUNT - 1) -> Step Type (INDIC_FULLBOXBLOCK)
//
//  Default LogPatterns.h (3 Log rules, 1 Step rule):
//   11 = [ ERROR ]   12 = [ WARN ]   13 = [ DEBUG ]   14 = Step
// ---------------------------------------------------------------------------
static constexpr int LOG_RULE_COUNT =
    static_cast<int>(sizeof(LOG_TYPE_RULES) / sizeof(LOG_TYPE_RULES[0]));
static constexpr int STEP_RULE_COUNT =
    static_cast<int>(sizeof(STEP_TYPE_RULES) / sizeof(STEP_TYPE_RULES[0]));
static constexpr int BOOKMARK_RULE_COUNT =
    static_cast<int>(sizeof(BOOKMARK_RULES) / sizeof(BOOKMARK_RULES[0]));

static constexpr int INDIC_LOG_BASE        = 11;
static constexpr int INDIC_STEP_BASE       = INDIC_LOG_BASE  + LOG_RULE_COUNT;
static constexpr int INDIC_BOOKMARK_BASE = INDIC_STEP_BASE + STEP_RULE_COUNT;

static inline LRESULT Sci(HWND h, UINT msg, WPARAM wp = 0, LPARAM lp = 0)
{
    return ::SendMessage(h, msg, wp, lp);
}

// Scintilla message/flag constants missing from the bundled Scintilla.h.
// Values are stable since Scintilla 2.x and will not change.
static constexpr UINT   SCI_GETMODEVENTMASK     = 2378;
static constexpr UINT   SCI_SETMODEVENTMASK     = 2359;
static constexpr LRESULT SC_MOD_CHANGEINDICATOR = 0x4000;

// ---------------------------------------------------------------------------
void InitStyles(HWND hSci)
{
    // Log Type: INDIC_TEXTFORE - changes text foreground color only
    for (int i = 0; i < LOG_RULE_COUNT; ++i)
    {
        const int idx = INDIC_LOG_BASE + i;
        Sci(hSci, SCI_INDICSETSTYLE, idx, INDIC_TEXTFORE);
        Sci(hSci, SCI_INDICSETFORE,  idx,
            static_cast<LPARAM>(LOG_TYPE_RULES[i].textColor));
    }

    // Step Type: INDIC_FULLBOXBLOCK - fills the background behind the text
    //
    //   SCI_INDICSETUNDER(TRUE) -> render below the text so text remains visible
    //   SCI_INDICSETALPHA(rule) -> per-rule opacity, see below
    //
    // Scintilla paints a line as: text background (which is where the
    // selection background goes) -> `under` indicators -> the text ->
    // non-`under` indicators. An opaque `under` indicator therefore lands on
    // top of the selection and replaces it, which is why these rules are
    // translucent by default: the user has to be able to see what they
    // selected. A rule that sets bgAlpha to 255 gets its exact color back and
    // gives up the selection on those lines.
    for (int i = 0; i < STEP_RULE_COUNT; ++i)
    {
        const int idx = INDIC_STEP_BASE + i;

        int alpha = STEP_TYPE_RULES[i].bgAlpha;
        if (alpha < 0)   alpha = 0;
        if (alpha > 255) alpha = 255;

        Sci(hSci, SCI_INDICSETSTYLE, idx, INDIC_FULLBOXBLOCK);
        Sci(hSci, SCI_INDICSETFORE,  idx,
            static_cast<LPARAM>(STEP_TYPE_RULES[i].bgColor));
        Sci(hSci, SCI_INDICSETALPHA, idx, alpha);
        Sci(hSci, SCI_INDICSETUNDER, idx, TRUE);  // render under text layer
    }

    // Bookmark: INDIC_TEXTFORE - same as Log Type
    for (int i = 0; i < BOOKMARK_RULE_COUNT; ++i)
    {
        const int idx = INDIC_BOOKMARK_BASE + i;
        Sci(hSci, SCI_INDICSETSTYLE, idx, INDIC_TEXTFORE);
        Sci(hSci, SCI_INDICSETFORE,  idx,
            static_cast<LPARAM>(BOOKMARK_RULES[i].textColor));
    }
}

// ---------------------------------------------------------------------------
void ClearAllHighlights(HWND hSci)
{
    const intptr_t docLen = static_cast<intptr_t>(Sci(hSci, SCI_GETLENGTH));
    if (docLen <= 0) return;

    const LRESULT origMask = Sci(hSci, SCI_GETMODEVENTMASK, 0, 0);
    Sci(hSci, SCI_SETMODEVENTMASK, origMask & ~SC_MOD_CHANGEINDICATOR, 0);

    for (int i = 0; i < LOG_RULE_COUNT; ++i)
    {
        Sci(hSci, SCI_SETINDICATORCURRENT, INDIC_LOG_BASE + i);
        Sci(hSci, SCI_INDICATORCLEARRANGE, 0, static_cast<LPARAM>(docLen));
    }
    for (int i = 0; i < STEP_RULE_COUNT; ++i)
    {
        Sci(hSci, SCI_SETINDICATORCURRENT, INDIC_STEP_BASE + i);
        Sci(hSci, SCI_INDICATORCLEARRANGE, 0, static_cast<LPARAM>(docLen));
    }
    for (int i = 0; i < BOOKMARK_RULE_COUNT; ++i)
    {
        Sci(hSci, SCI_SETINDICATORCURRENT, INDIC_BOOKMARK_BASE + i);
        Sci(hSci, SCI_INDICATORCLEARRANGE, 0, static_cast<LPARAM>(docLen));
    }

    Sci(hSci, SCI_SETMODEVENTMASK, origMask, 0);
}

// ---------------------------------------------------------------------------
void ApplyHighlights(HWND hSci,
                     const std::vector<Match>& matches)
{
    if (matches.empty()) return;

    // Each SCI_INDICATORFILLRANGE normally fires SCN_MODIFIED(CHANGEINDICATOR)
    // back to NPP via a synchronous SendMessage round-trip (~120 µs per fill).
    // For 64k+ matches that adds up to 7+ seconds. Temporarily mask out
    // CHANGEINDICATOR so Scintilla skips the notification chain during bulk fill.
    const LRESULT origMask = Sci(hSci, SCI_GETMODEVENTMASK, 0, 0);
    Sci(hSci, SCI_SETMODEVENTMASK, origMask & ~SC_MOD_CHANGEINDICATOR, 0);

    for (const auto& m : matches)
    {
        int idx;
        if      (m.type == MatchType::LOG_TYPE)   idx = INDIC_LOG_BASE        + m.ruleIndex;
        else if (m.type == MatchType::BOOKMARK) idx = INDIC_BOOKMARK_BASE + m.ruleIndex;
        else                                      idx = INDIC_STEP_BASE       + m.ruleIndex;

        Sci(hSci, SCI_SETINDICATORCURRENT, idx);
        Sci(hSci, SCI_INDICATORFILLRANGE,
            static_cast<WPARAM>(m.byteOffset),
            static_cast<LPARAM>(m.length));
    }

    Sci(hSci, SCI_SETMODEVENTMASK, origMask, 0);

    ::RedrawWindow(hSci, nullptr, nullptr,
                   RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
}

// ---------------------------------------------------------------------------
void ClearStepRange(HWND hSci, intptr_t start, intptr_t len)
{
    if (len <= 0) return;

    const LRESULT origMask = Sci(hSci, SCI_GETMODEVENTMASK, 0, 0);
    Sci(hSci, SCI_SETMODEVENTMASK, origMask & ~SC_MOD_CHANGEINDICATOR, 0);

    for (int i = 0; i < STEP_RULE_COUNT; ++i)
    {
        Sci(hSci, SCI_SETINDICATORCURRENT, INDIC_STEP_BASE + i);
        Sci(hSci, SCI_INDICATORCLEARRANGE,
            static_cast<WPARAM>(start), static_cast<LPARAM>(len));
    }

    Sci(hSci, SCI_SETMODEVENTMASK, origMask, 0);
}

// ---------------------------------------------------------------------------
void RefillStepRange(HWND                      hSci,
                     const std::vector<Match>& matches,
                     intptr_t                  start,
                     intptr_t                  end)
{
    if (end <= start || matches.empty()) return;

    const LRESULT origMask = Sci(hSci, SCI_GETMODEVENTMASK, 0, 0);
    Sci(hSci, SCI_SETMODEVENTMASK, origMask & ~SC_MOD_CHANGEINDICATOR, 0);

    // `matches` is ordered by byteOffset ascending (ScanBuffer scans left to
    // right), so the walk can stop as soon as it passes `end`. The skip at the
    // front stays a linear compare rather than a binary search: a Step match
    // can start before `start` and reach into the range, and the number of
    // matches that do is not bounded by anything cheap to compute.
    for (const auto& m : matches)
    {
        if (m.byteOffset >= end) break;
        if (m.type != MatchType::STEP_TYPE) continue;
        if (m.byteOffset + m.length <= start) continue;

        Sci(hSci, SCI_SETINDICATORCURRENT, INDIC_STEP_BASE + m.ruleIndex);
        Sci(hSci, SCI_INDICATORFILLRANGE,
            static_cast<WPARAM>(m.byteOffset),
            static_cast<LPARAM>(m.length));
    }

    Sci(hSci, SCI_SETMODEVENTMASK, origMask, 0);
}
