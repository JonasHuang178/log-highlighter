## 1. Fix the Scintilla constants

- [x] 1.1 In `external/Scintilla.h`, add `SCI_GETSELECTIONSTART` (2143) and `SCI_GETSELECTIONEND` (2145)
- [x] 1.2 Correct `SCI_SETSELECTIONEND` from 2143 to 2144 — 2143 is the getter, so the old definition was a silent no-op for any caller

## 2. Add the renderer functions

- [x] 2.1 Declare `ClearStepRange` and `RefillStepRange` in `src/log-highlighter.h` with a comment block explaining why only Step indicators are involved
- [x] 2.2 Implement `ClearStepRange` — clear every Step indicator over the range, with `SC_MOD_CHANGEINDICATOR` masked out
- [x] 2.3 Implement `RefillStepRange` — walk `matches`, refill Step matches overlapping the range, stop once past the end
- [x] 2.4 Leave `ApplyHighlights` and `ClearAllHighlights` untouched

## 3. Track the lifted range per buffer

- [x] 3.1 Add `selMaskStart` / `selMaskEnd` to `BufferState`, defaulting to -1
- [x] 3.2 Add `SyncSelectionMask` to `src/Plugin.cpp`: compare, restore the old range, record the new one, lift it
- [x] 3.3 Return early when the buffer has no matches or has never been parsed
- [x] 3.4 Treat an empty selection as nothing lifted

## 4. Wire it into the notification handler

- [x] 4.1 Call `SyncSelectionMask` from `SCN_UPDATEUI`, after the viewport box refresh
- [x] 4.2 Reset the range in the Parse Log success path, after `ApplyHighlights`
- [x] 4.3 Reset the range in the Parse Log cancelled path
- [x] 4.4 Reset the range for every buffer in `MarkAllBuffersStale`, without refilling

## 5. Put bgAlpha back to opaque

- [x] 5.1 Change the `StepTypeRule` default from 140 to 255
- [x] 5.2 Rewrite the field comment — the selection stays visible at any value now
- [x] 5.3 Set the shipped `"Step"` entry back to 255

## 6. Document it

- [x] 6.1 In `README.md`, replace the translucency paragraph in the Step Type section with how the lift works
- [x] 6.2 In `README.md`, update the `bgAlpha` row of the field table
- [x] 6.3 In `README.md`, add an implementation note describing the lift, the single-span simplification, and the three reset points

## 7. Build and verify

- [x] 7.1 Build Release x64 — clean
      (remaining warnings are pre-existing: C4312 in `ProgressDialog.cpp`, LNK4070 from the
      stale name in `log-highlighter.def`)
- [ ] 7.2 Drag a selection across a Step line: the selection looks the same inside the Step
      background as it does on the whitespace before it
- [ ] 7.3 Move the selection away: the background comes back with no gap
- [ ] 7.4 Select across several Step lines at once, then collapse the selection — every background
      is restored
- [ ] 7.5 Scroll and move the caret with no selection: no flicker, backgrounds untouched
- [ ] 7.6 Edit the document, then drag a selection: nothing is painted at a shifted offset
- [ ] 7.7 Ctrl+Alt+Q with a selection already active, then move the selection: no stale gap
- [ ] 7.8 A large file with many Step matches still drags smoothly

## 8. Archive

- [x] 8.1 Run `openspec validate lift-step-bg-under-selection --strict`
- [x] 8.2 Run `openspec archive lift-step-bg-under-selection`
- [x] 8.3 Run `openspec validate --specs` — zero failures
