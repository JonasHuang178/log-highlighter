## Why

Making the Step background translucent did not solve the problem it was meant
to solve. Dragging a selection across a Step line still shows no selection: the
leading whitespace before the keyword turns the normal selection grey, and from
the keyword onwards there is nothing. The boundary of the Step indicator is
visible as the point where the selection stops being drawn.

Blending was always the weaker answer. A translucent background still puts a
colour on top of the selection, so the selection is reduced to a tint of itself
— and the tint is `(255 - bgAlpha) / 255` of the selection colour over a
background the user chose to be visible. On a pale green, that difference is
within noise. Lowering `bgAlpha` further trades the feature away: at the point
where the selection is crisp the background is barely there.

The alternative rejected in the previous change is the one that actually works:
remove the Step indicator from the range the user has selected, and put it back
when the selection moves. Where there is no indicator, the selection renders
exactly as it does everywhere else in the editor.

## What Changes

- **Add** `ClearStepRange` and `RefillStepRange` to the renderer — lift Step
  backgrounds over a byte range, and restore them from the match list
- **Add** `selMaskStart` / `selMaskEnd` to `BufferState`, recording the range
  currently lifted
- **Add** a `SyncSelectionMask` step to the `SCN_UPDATEUI` handler: restore the
  previously lifted range, then lift the current selection. An unchanged
  selection does nothing
- **Change** the `bgAlpha` default back to 255, since the exact colour no longer
  costs the selection. The field stays, for a user who wants a translucent
  background for its own sake
- **Reset** the lifted range on Parse Log and when `SCN_MODIFIED` marks a buffer
  stale, since both invalidate the offsets it is expressed in
- **Fix** `SCI_SETSELECTIONEND` in `external/Scintilla.h`, which was defined as
  2143 — that is `SCI_GETSELECTIONSTART`. Nothing called it, so nothing was
  broken, but the next caller would have got a silent no-op

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `per-buffer-state`: `BufferState` records the lifted range, and `SCN_UPDATEUI`
  maintains it
- `log-patterns-config`: `bgAlpha` defaults to 255 and no longer carries the
  selection-visibility contract

## Impact

- `src/log-highlighter.h` / `src/log-highlighter.cpp` — two new functions
- `src/Plugin.h` — `BufferState` gains two fields
- `src/Plugin.cpp` — `SyncSelectionMask`, the `SCN_UPDATEUI` call, and three
  places that reset the range
- `external/Scintilla.h` — `SCI_GETSELECTIONSTART` and `SCI_GETSELECTIONEND`
  added, `SCI_SETSELECTIONEND` corrected to 2144
- `config/LogPatterns.h` — the `bgAlpha` default and the shipped entry go back
  to 255; the field comment no longer claims translucency is what keeps the
  selection visible
- `README.md` — the Step Type section describes the lift instead of the blend
- `SCN_UPDATEUI` now does indicator work. It remains true that no notification
  starts a parse, a scan or a cache fill
