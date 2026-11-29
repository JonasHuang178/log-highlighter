## ADDED Requirements

### Requirement: BOOKMARK end-of-line validation
The scanner SHALL validate what follows a BOOKMARK keyword hit before recording a match, whenever
the rule that produced the hit has `atLineEnd = true`:

1. Any run of space (`' '`) and tab (`'\t'`) characters immediately after the keyword is skipped.
2. The next character MUST be a carriage return (`'\r'`) or a newline (`'\n'`), OR the position
   MUST be at the end of the buffer.

If validation fails the hit SHALL be discarded. If it passes the match SHALL be recorded with
`length` set to the byte length of the keyword itself, so that skipped trailing whitespace is
accepted by the validator but not covered by the match.

When the rule has `atLineEnd = false` the hit SHALL be recorded unconditionally, as before. A
discarded hit SHALL produce no highlight, no Overview Panel mark and no Ctrl+Alt+W stop, all three
being derived from the recorded match list.

#### Scenario: Keyword at end of line
- **WHEN** a rule for `"Start test"` has `atLineEnd = true` and a line is `Start test`
- **THEN** a BOOKMARK match is recorded for that line

#### Scenario: Keyword followed by more text
- **WHEN** a rule for `"Start test"` has `atLineEnd = true` and a line is `Start test End`
- **THEN** no BOOKMARK match is recorded for that line

#### Scenario: Trailing whitespace tolerated
- **WHEN** the line is `Start test` followed by two spaces and a line ending
- **THEN** a BOOKMARK match is recorded
- **AND** its `length` is the byte length of `Start test`, excluding the spaces

#### Scenario: Last line without a line ending
- **WHEN** the keyword ends the final line of the document and no newline follows it
- **THEN** a BOOKMARK match is recorded

#### Scenario: Both line-ending conventions
- **WHEN** the document uses `\r\n` in one case and `\n` in another
- **THEN** the keyword at the end of a line matches in both

#### Scenario: Validation disabled
- **WHEN** a rule has `atLineEnd = false` and a line is `Start test End`
- **THEN** a BOOKMARK match is recorded, as it was before the field existed
