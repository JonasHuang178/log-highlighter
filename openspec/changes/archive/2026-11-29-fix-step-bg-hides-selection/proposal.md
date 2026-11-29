## Why

Selecting text on a Step line shows no selection. The text highlights, the
background is the configured green, but dragging the mouse across it looks
exactly like not dragging across it — the user cannot see what they have
selected.

The cause is the layering in `InitStyles`:

```cpp
Sci(hSci, SCI_INDICSETSTYLE, idx, INDIC_FULLBOXBLOCK);
Sci(hSci, SCI_INDICSETALPHA, idx, 255);   // fully opaque
Sci(hSci, SCI_INDICSETUNDER, idx, TRUE);  // render under text layer
```

Scintilla draws a line in this order: text background — which is where the
selection background is painted — then indicators marked `under`, then the text
itself, then indicators not marked `under`. An opaque `under` indicator
therefore lands on top of the selection background and replaces it. The
selection is still there, and Ctrl+C still copies it; it is simply invisible.

Opacity was chosen so the configured colour renders exactly. It is the wrong
trade: a background colour that is 1 % off is a cosmetic detail, and a selection
you cannot see is a broken editor.

## What Changes

- **Add** a fourth field `bgAlpha` to `StepTypeRule`, passed to
  `SCI_INDICSETALPHA` for that rule's indicator
- **Change** the default from 255 (opaque) to 140, so the selection background
  shows through as a visible tint
- **Keep** `INDIC_FULLBOXBLOCK` and `SCI_INDICSETUNDER(TRUE)` — the box must
  stay under the text or it covers the characters
- **Keep** 255 available, for a user who prefers the exact colour and does not
  select text on Step lines

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `log-patterns-config`: `StepTypeRule` gains `bgAlpha`

## Impact

- `config/LogPatterns.h` — `StepTypeRule` gains a field; the shipped entry sets
  it explicitly
- `src/log-highlighter.cpp` — `InitStyles` reads the per-rule alpha instead of
  hard-coding 255; the comment block loses the "fully opaque" claim
- `README.md` — the Step Type section and the field table document `bgAlpha` and
  what it trades away
- Step backgrounds render slightly lighter than the configured RGB, because the
  colour is now blended with whatever is behind it
- Log Type and Bookmark rules are untouched: `INDIC_TEXTFORE` changes the
  foreground only and never covered the selection
