## Why

Bookmark matching is exact, case-sensitive and position-free: a keyword counts
wherever it appears in a line. That makes a keyword match its own supersets,
which is wrong whenever a log reuses a phrase as the start of a longer one:

```
Line 200: Start test
Line 400: Start test End
```

Both lines match `"Start test"`, so both are coloured and both become Ctrl+Alt+W
stops. The user wanting line 200 as a milestone gets line 400 as a stop they
never asked for, and no amount of editing `BOOKMARK_RULES[]` fixes it — any
exact substring of line 200 is also a substring of line 400.

The keyword can be written to carry the line ending (`"Start test\r\n"`), which
does work today because `ScanBuffer` feeds every byte to the automaton including
`\r` and `\n`. It is a poor answer: it hard-codes the document's line-ending
convention, fails on the last line of a file with no trailing newline, fails on a
line with trailing whitespace, and extends the coloured range over the invisible
line-ending bytes.

STEP_TYPE already solves the same class of problem properly — the automaton
reports a prefix hit and the scanner validates what follows before recording a
match. Bookmarks get the same treatment, opt-in per rule.

## What Changes

- **Add** a fourth field `atLineEnd` to `BookmarkRule`. When `true`, a keyword
  hit is recorded only if what follows it on the line is nothing but optional
  spaces and tabs
- **Add** post-match validation for BOOKMARK hits in `ScanBuffer`, mirroring the
  existing STEP_TYPE validation
- **Keep** `false` as the default, so an entry written with three initialisers
  keeps today's behaviour exactly
- **Keep** the recorded `length` at the keyword's own byte length — trailing
  whitespace is accepted by the validator but not coloured
- **Set** the shipped `"Start test"` entry to `atLineEnd = true`, so the default
  build demonstrates the field

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `log-patterns-config`: `BookmarkRule` gains `atLineEnd`
- `scanner`: BOOKMARK hits are validated before being recorded when the rule
  asks for it

## Impact

- `config/LogPatterns.h` — `BookmarkRule` gains a field; the shipped entry sets
  it to `true`
- `src/Parser.cpp` — the BOOKMARK branch of `ScanBuffer` validates instead of
  recording unconditionally
- `README.md` — the Bookmark Type section and the field table document
  `atLineEnd`
- A rule left at `atLineEnd = false` behaves exactly as before, so no existing
  configuration changes meaning
- A rule switched to `true` loses the highlight, the Overview Panel mark and the
  Ctrl+Alt+W stop on every line where the keyword is not at the end — all three
  follow from the match list, which is the intended single point of control
