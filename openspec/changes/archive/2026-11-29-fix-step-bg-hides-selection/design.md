## Context

Step Type is the only rule type that paints a background. Log Type and Bookmark
use `INDIC_TEXTFORE`, which changes the glyph colour and touches no pixels
behind it, so neither has ever interfered with the selection.

What the editor actually does per line, in order:

| Step | What is drawn |
|---|---|
| 1 | text background per style — **and the selection background**, when the selection is drawn in the base layer, which is the default |
| 2 | indicators with `SCI_INDICSETUNDER(TRUE)` |
| 3 | the text |
| 4 | indicators with `SCI_INDICSETUNDER(FALSE)` |

The Step indicator sits at stage 2 with alpha 255. Stage 1 has already painted
the selection, stage 2 paints over all of it, and stage 3 puts the text back on
top. The result reads as "selection does nothing on these lines".

Note that in-editor rendering — indicator indices, styles, alpha and layering —
has no capability of its own under `openspec/specs/`. The phase-1
`text-highlighter` spec is archived and was never promoted. This change does not
create that capability; it treats `bgAlpha` as part of the rule configuration,
which is where a user meets it. The gap is worth recording: the layering decision
being fixed here was never written down anywhere.

## Goals / Non-Goals

**Goals:**
- A selection on a Step line is visibly different from no selection
- The step background stays a background: text on top, readable
- The user can tune or restore the old behaviour without touching `src/`

**Non-Goals:**
- Pixel-exact reproduction of the configured RGB — that is what causes the bug
- Changing how Log Type or Bookmark rules render
- Touching Scintilla settings that belong to Notepad++ (see below)
- A crisp, unblended selection on Step lines — see the rejected alternative

## Decisions

### Decision: Translucency, not a layer change

Scintilla 5 can draw the selection translucently *over* the text with
`SCI_SETSELECTIONLAYER(SC_LAYER_OVER_TEXT)`. That would fix the symptom while
keeping the step colour exact, and it was rejected: the selection layer is a
per-view Scintilla setting owned by Notepad++, not by a plugin. Setting it would
change how selection looks in every document in the session, including files
this plugin has never parsed, and would need a matching selection alpha to avoid
hiding the text. A plugin that silently restyles the host editor's selection is
worse than one whose own highlight is a few percent lighter.

### Decision: Rejected — clearing the indicator under the selection

The alternative that preserves the exact colour: on `SCN_UPDATEUI`, clear the
step indicators inside the current selection and refill them when the selection
moves away.

Rejected on two grounds. It needs per-buffer state tracking which range is
currently cleared, correct refill from the sorted match list, and handling for
multiple selections and rectangular selection — and a single mistake leaves the
document visually wrong until the next Ctrl+Alt+Q. More importantly it puts real
work on a notification: `SCN_UPDATEUI` fires continuously while the mouse drags,
and the plugin's standing rule is that a notification flags or repaints and
nothing else.

If the blended selection turns out to be too subtle to work with, this is the
next thing to try — not a lower alpha.

### Decision: Per-rule field rather than one global constant

`bgAlpha` belongs next to the colour it modifies. A rule with a pale background
needs a different value from one with a saturated background, and the alternative
home — `config/OverviewConfig.h` — is about the minimap panel, so a text-render
setting there would be filed under the wrong heading. `StepTypeRule` gaining a
fourth field also matches what `BookmarkRule` does with `showInPanel`: the fields
that affect one rule live on that rule.

### Decision: Default 140

The field defaults to 140 through an in-class initialiser, so an entry written
with three values gets the fix rather than keeping the bug. 140 is a little over
half opacity: enough of the configured colour to read as that colour, enough of
what is behind it for the selection to register.

```cpp
struct StepTypeRule {
    const char* prefix;
    COLORREF    bgColor;
    bool        showInPanel;
    int         bgAlpha = 140;   // 0 = invisible, 255 = opaque (hides selection)
};
```

The exact number is a judgement call, which is the argument for making it a
field: a user who disagrees edits one integer and rebuilds.

### Decision: The shipped entry states the value explicitly

`{ "Step", MAKE_BGR(180, 230, 180), false, 140 }` — a reader opening
`LogPatterns.h` sees that the column exists and what a reasonable value looks
like, instead of discovering the field from the README.

## Risks / Trade-offs

- [Trade-off] The rendered step background no longer equals the configured RGB.
  It is blended with the editor background, so a light green comes out lighter.
  A user who wants the old look sets `bgAlpha` to 255 and accepts the invisible
  selection.
- [Risk] The blended selection may read as too subtle on a pale background,
  since the difference is the selection colour scaled by `255 - bgAlpha`. The
  mitigation available to the user is a lower `bgAlpha`; the real fix if that is
  not enough is the rejected alternative above, not a tiny alpha.
- [Risk] Not verified by running it. The change is one `SCI_INDICSETALPHA`
  argument, and the layering it relies on is Scintilla's documented draw order,
  but how legible the blended selection is on a given colour scheme can only be
  judged by looking at it.
