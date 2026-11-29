## MODIFIED Requirements

### Requirement: BookmarkRule struct
`BookmarkRule` in `config/LogPatterns.h` SHALL have four fields:

| Field | Type | Description |
|---|---|---|
| `keyword` | `const char*` | Exact UTF-8 string to match (case-sensitive) |
| `textColor` | `COLORREF` | Foreground color applied to the matched keyword, expressed as `MAKE_BGR(r,g,b)` |
| `showInPanel` | `bool` | `true` = show a colored tick mark in the Overview Panel |
| `atLineEnd` | `bool` | `true` = record a match only when the keyword is at the end of its line |

`atLineEnd` SHALL default to `false`, so an entry written with three
initialisers SHALL compile and SHALL behave as it did before the field existed.

Matching is exact and case-sensitive, and applies to any keyword configured in
`BOOKMARK_RULES[]` — these semantics do not depend on which keywords ship.

#### Scenario: BookmarkRule matched
- **WHEN** a line contains the exact string defined in a `BookmarkRule` keyword
- **AND** the rule has `atLineEnd = false`
- **THEN** the keyword text is highlighted with the specified foreground color
- **AND** if `showInPanel` is `true`, a colored mark appears in the Overview Panel

#### Scenario: Bookmark matching is case-sensitive
- **WHEN** a `BookmarkRule` keyword is configured
- **AND** a line contains the same text in different casing
- **THEN** no match is recorded

#### Scenario: Bookmark keyword is a jump target
- **WHEN** a line matches any entry in `BOOKMARK_RULES[]`
- **THEN** that line is a Ctrl+Alt+W navigation target

#### Scenario: Keyword is the prefix of a longer phrase
- **WHEN** a rule for `"Start test"` has `atLineEnd = true`
- **AND** one line is `Start test` and another is `Start test End`
- **THEN** only the first line is highlighted, marked in the panel and visited by Ctrl+Alt+W

#### Scenario: Field omitted
- **WHEN** an entry in `BOOKMARK_RULES[]` supplies only `keyword`, `textColor` and `showInPanel`
- **THEN** `atLineEnd` is `false` and the keyword matches anywhere in a line
