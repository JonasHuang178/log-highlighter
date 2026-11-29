## MODIFIED Requirements

### Requirement: StepTypeRule struct
`StepTypeRule` in `config/LogPatterns.h` SHALL have four fields:

| Field | Type | Description |
|---|---|---|
| `prefix` | `const char*` | Literal text before the digit sequence, e.g. `"Step"` |
| `bgColor` | `COLORREF` | Background color applied from prefix start to end-of-line, expressed as `MAKE_BGR(r,g,b)` |
| `showInPanel` | `bool` | `true` = show a colored tick mark in the Overview Panel |
| `bgAlpha` | `int` | Opacity of the background, 0–255, applied through `SCI_INDICSETALPHA` |

Match rule: `<prefix>` + one or more ASCII digits + (space character OR end-of-line).
The highlighted range runs from the first character of the prefix to the last character of the line (excluding the newline).

Invalid: `Step ` (no digits), `Stepname` (letter after prefix), `Step1init` (non-space/EOL after digits).

`bgAlpha` SHALL default to 255 and SHALL be clamped to 0–255 before it reaches
Scintilla. At 255 the background SHALL render as the configured color with no
blending. `bgAlpha` SHALL NOT affect whether a selection is visible on these
lines: the background is removed over the selected range instead, as the
`per-buffer-state` capability requires.

#### Scenario: Step not matched on non-digit suffix
- **WHEN** the text is `Step1init`
- **THEN** no STEP_TYPE match is recorded

#### Scenario: Default opacity
- **WHEN** an entry in `STEP_TYPE_RULES[]` supplies only `prefix`, `bgColor` and `showInPanel`
- **THEN** `bgAlpha` is 255 and the background renders as the configured color

#### Scenario: Translucent background requested
- **WHEN** a rule sets `bgAlpha` to a value below 255
- **THEN** the background is blended with what is behind it and renders lighter

#### Scenario: Selection visible at any opacity
- **WHEN** the user selects text on a line carrying a Step background
- **THEN** the selection is visible whatever `bgAlpha` the rule uses

#### Scenario: Text remains readable
- **WHEN** any `bgAlpha` value is configured
- **THEN** the line's text is drawn on top of the background, not covered by it
