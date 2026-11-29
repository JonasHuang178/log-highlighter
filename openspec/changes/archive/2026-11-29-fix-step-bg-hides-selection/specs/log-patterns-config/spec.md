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

`bgAlpha` SHALL default to 140 and SHALL be clamped to 0–255 before it reaches
Scintilla. A value below 255 SHALL leave the selection background visible
through the step background, because the step indicator is drawn under the text
and therefore on top of the selection. A value of 255 SHALL render the
configured color exactly and SHALL hide the selection on those lines.

#### Scenario: Step not matched on non-digit suffix
- **WHEN** the text is `Step1init`
- **THEN** no STEP_TYPE match is recorded

#### Scenario: Selection visible on a step line
- **WHEN** a rule uses the default `bgAlpha`
- **AND** the user selects text on a line carrying that rule's background
- **THEN** the selected text renders differently from the unselected text on that line

#### Scenario: Opaque background requested
- **WHEN** a rule sets `bgAlpha` to 255
- **THEN** the background renders as the configured color with no blending
- **AND** a selection on that line is not visible

#### Scenario: Field omitted
- **WHEN** an entry in `STEP_TYPE_RULES[]` supplies only `prefix`, `bgColor` and `showInPanel`
- **THEN** `bgAlpha` is 140

#### Scenario: Text remains readable
- **WHEN** any `bgAlpha` value is configured
- **THEN** the line's text is drawn on top of the background, not covered by it
