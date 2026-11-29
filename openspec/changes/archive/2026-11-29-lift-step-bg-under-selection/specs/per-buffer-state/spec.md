## ADDED Requirements

### Requirement: Step backgrounds are lifted under the selection
`BufferState` SHALL record the byte range over which Step backgrounds are currently removed, as
`selMaskStart` and `selMaskEnd`, both -1 when nothing is removed.

On `SCN_UPDATEUI` the plugin SHALL read the extent of the selection and, when it differs from the
recorded range, refill the Step backgrounds over the recorded range and then clear them over the
new one. When the extent is unchanged the plugin SHALL do nothing. When the buffer has no match
list, or has never been parsed, the plugin SHALL do nothing.

Only Step indicators SHALL be affected. Refilling SHALL take its content from the buffer's match
list, which the `scanner` capability orders by `byteOffset`.

Handling this notification SHALL NOT trigger any parse, scan or cache fill.

#### Scenario: Selection on a step line
- **WHEN** the user selects text on a line carrying a Step background
- **THEN** the Step background is removed over the selected range
- **AND** the selection renders as it does on text with no Step background

#### Scenario: Selection moved away
- **WHEN** the selection moves off a line that carried a Step background
- **THEN** that line's Step background is refilled from the match list

#### Scenario: Selection collapsed
- **WHEN** the user clicks once, leaving an empty selection
- **THEN** no range is recorded as removed
- **AND** every Step background is present

#### Scenario: Scrolling with no selection change
- **WHEN** `SCN_UPDATEUI` fires because the view scrolled and the selection extent is unchanged
- **THEN** no indicator is cleared or refilled

#### Scenario: Unparsed buffer
- **WHEN** the user selects text in a buffer that has never been parsed
- **THEN** no indicator work occurs

---

### Requirement: The lifted range is dropped when its offsets stop being valid
The recorded range SHALL be reset to -1, without refilling, when `SCN_MODIFIED` marks buffers
stale, and SHALL be reset after Parse Log completes and after Parse Log is cancelled.

#### Scenario: Document edited while a selection was active
- **WHEN** the document is edited after a range was recorded as removed
- **THEN** the recorded range is dropped
- **AND** no Step background is refilled at an offset the edit has shifted

#### Scenario: Parse Log with a selection active
- **WHEN** Parse Log completes while text is selected
- **THEN** every Step background has been refilled by the apply phase
- **AND** the recorded range is reset, so the next `SCN_UPDATEUI` lifts the background under the
  current selection again

#### Scenario: Parse Log cancelled with a selection active
- **WHEN** Parse Log is cancelled while text is selected
- **THEN** all highlights are cleared and the recorded range is reset
