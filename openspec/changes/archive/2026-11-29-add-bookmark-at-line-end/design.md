## Context

`ScanBuffer` records a hit the moment the automaton reports one, for both
LOG_TYPE and BOOKMARK:

```cpp
if (type == MatchType::LOG_TYPE || type == MatchType::BOOKMARK)
{
    results.push_back({ type, ruleIndex, matchStart - text, out.len });
}
else // STEP_TYPE — prefix matched; validate digit(s) + space/EOL
```

STEP_TYPE is the only type that validates, because a prefix is meaningless
without the digits behind it. Bookmarks had no equivalent need until a keyword
turned out to be the prefix of a longer phrase in the same log.

The machinery to fix it is already in place: `DecodePattern` hands the branch a
`ruleIndex`, so the scanner can read the rule that produced the hit and decide
per rule. Nothing else in the plugin needs to know — the highlight, the Overview
Panel mark and the Ctrl+Alt+W stop are all derived from the match list, so a hit
that is never recorded disappears from all three at once.

## Goals / Non-Goals

**Goals:**
- A bookmark keyword can be required to sit at the end of its line
- The default stays exactly as it is, including for entries written before this
  change
- Trailing whitespace does not defeat the check
- Both line-ending conventions and a final line without a newline all work

**Non-Goals:**
- Regular expressions, wildcards or case-insensitive matching
- The symmetric option (keyword must be at the *start* of a line) — nothing asks
  for it, and adding both would mean a mode enum rather than a bool
- Applying the same field to `LogTypeRule` — a log level appears mid-line by
  nature, so the field would never be set
- Whole-line equality (keyword must be the entire line) — see the decision below

## Decisions

### Decision: `atLineEnd` rather than whole-line equality

Two rules would both exclude `Start test End`:

| Rule | `Start test` | `10:23:40 Start test` | `Start test End` |
|---|---|---|---|
| keyword is at end of line | match | match | no match |
| keyword *is* the whole line | match | no match | no match |

Real logs prefix lines with timestamps, thread ids and levels, so whole-line
equality would fail on the common case and the user would have to encode the
timestamp into the keyword. End-of-line anchoring is the weaker constraint and
the one that survives contact with a real file.

### Decision: Tolerate trailing spaces and tabs

A line that ends `Start test  ` — a trailing space from the writer's format
string, or a tab — is the same milestone to a reader. A validator that rejected
it would be technically defensible and practically a trap, because the
difference is invisible in the editor.

Only space (`' '`) and tab (`'\t'`) are skipped. Any other character, including
a second keyword or punctuation, fails the check.

### Decision: `length` stays the keyword's own length

The validator may skip trailing whitespace to reach the line ending, but the
recorded `Match` still covers the keyword alone. Colouring trailing whitespace
would put an indicator over bytes the user cannot see, and the `scanner` spec's
`length` contract for BOOKMARK — "the byte length of the matched keyword" —
stays true as written.

### Decision: Default `false`, declared in the struct

```cpp
struct BookmarkRule {
    const char* keyword;
    COLORREF    textColor;
    bool        showInPanel;
    bool        atLineEnd = false;
};
```

An in-class initialiser means a three-initialiser entry keeps compiling and
keeps behaving as before, so this change cannot silently alter an existing
configuration. A user who wants the new behaviour opts in by writing a fourth
value.

### Decision: Validate in the scanner, not in the navigator

Filtering in `BookmarkLinesFrom` would have given a jump-only version of the
feature: line 400 would stay coloured but stop being a Ctrl+Alt+W target. That
splits one concept into two behaviours and leaves the user looking at a
highlighted line that the navigation refuses to visit. Rejecting the hit at scan
time keeps colour, panel mark and navigation telling the same story.

The cost is that the field cannot express "colour it but do not stop there". If
that is ever wanted it is a second field, not a reinterpretation of this one.

### Decision: The shipped entry sets `atLineEnd = true`

`config/LogPatterns.h` is user-owned content, and its entries are illustrative
rather than normative. Shipping the one bookmark rule with the field set to
`true` is what makes the field discoverable: the reader opening the file sees a
fourth column with a value, not a default they have to learn about from the
README.

## Risks / Trade-offs

- [Risk] A user who relied on a bookmark keyword matching mid-line and then
  copies the shipped entry's `true` loses those stops. Mitigated by the default
  being `false` and by the README stating what the field excludes.
- [Trade-off] One more field in a struct the user edits by hand. Accepted: the
  alternative is a keyword that silently matches its own supersets, which is the
  bug being fixed.
- [Trade-off] The check runs for every BOOKMARK hit, including rules that leave
  the field `false`. The cost is one branch per hit, against a scan that is
  already O(N) over the document.
