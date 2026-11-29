## 1. Add the field

- [x] 1.1 In `config/LogPatterns.h`, add `int bgAlpha = 140;` to `struct StepTypeRule`
- [x] 1.2 Document it in the struct's comment block — what it trades, and that 255 brings back the invisible selection
- [x] 1.3 Update the `STEP_TYPE_RULES[]` column header comment
- [x] 1.4 Set the shipped `"Step"` entry to `140` explicitly

## 2. Use it in the renderer

- [x] 2.1 In `src/log-highlighter.cpp`, pass `STEP_TYPE_RULES[i].bgAlpha` to `SCI_INDICSETALPHA` instead of the literal 255
- [x] 2.2 Clamp the value to 0–255 so a typo cannot reach Scintilla as something else
- [x] 2.3 Rewrite the comment block above the loop: it currently states "fully opaque" as the design, which is the bug
- [x] 2.4 Keep `SCI_INDICSETUNDER(TRUE)` — without it the box paints over the glyphs
- [x] 2.5 Leave the Log Type and Bookmark loops untouched

## 3. Document it

- [x] 3.1 In `README.md`, extend the Step Type section: the background is translucent so the selection shows through, and `bgAlpha` tunes it
- [x] 3.2 In `README.md`, add `bgAlpha` to the "Add a Step Type prefix" field table
- [x] 3.3 State the consequence plainly — the rendered colour is lighter than the configured RGB, and 255 restores the exact colour at the cost of the selection

## 4. Build and verify

- [x] 4.1 Build Release x64 — clean
      (remaining warnings are pre-existing: C4312 in `ProgressDialog.cpp`, LNK4070 from the
      stale name in `log-highlighter.def`)
- [ ] 4.2 Ctrl+Alt+Q on a file with Step lines, then drag a selection across one: the selection is visibly different from the unselected line
- [ ] 4.3 The step text is still readable — the box is under the text, not over it
- [ ] 4.4 Set `bgAlpha` to 255, rebuild: the colour is exact again and the selection is invisible, confirming the field is what controls it
- [ ] 4.5 Log Type and Bookmark keywords are unchanged

## 5. Archive

- [x] 5.1 Run `openspec validate fix-step-bg-hides-selection --strict`
- [x] 5.2 Run `openspec archive fix-step-bg-hides-selection`
- [x] 5.3 Run `openspec validate --specs` — zero failures
