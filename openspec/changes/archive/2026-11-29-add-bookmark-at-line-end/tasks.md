## 1. Add the field to the rule table

- [x] 1.1 In `config/LogPatterns.h`, add `bool atLineEnd = false;` to `struct BookmarkRule`
- [x] 1.2 Document the field in the struct's comment block — what `true` requires, and that trailing spaces and tabs are tolerated
- [x] 1.3 Update the `BOOKMARK_RULES[]` column header comment to name the fourth column
- [x] 1.4 Set the shipped `"Start test"` entry to `atLineEnd = true`

## 2. Validate BOOKMARK hits in the scanner

- [x] 2.1 In `src/Parser.cpp`, split the BOOKMARK case out of the `LOG_TYPE || BOOKMARK` branch
- [x] 2.2 For a BOOKMARK hit whose rule has `atLineEnd`, skip `' '` and `'\t'` after the keyword, then require `'\r'`, `'\n'` or end of buffer; `continue` when the check fails
- [x] 2.3 Record the match with `length` set to the keyword's own byte length, unchanged
- [x] 2.4 Leave the LOG_TYPE path exactly as it was

## 3. Document it

- [x] 3.1 In `README.md`, extend the Bookmark Type section — the shipped entry is anchored to the end of the line, and what that excludes
- [x] 3.2 In `README.md`, add `atLineEnd` to the "Add a Bookmark keyword" field table and show a four-column example
- [x] 3.3 Note that the three fields of `LogTypeRule` and `BookmarkRule` are no longer identical, since the README said they were

## 4. Build and verify

- [x] 4.1 Build Release x64 — clean
      (remaining warnings are pre-existing: C4312 in `ProgressDialog.cpp`, LNK4070 from the
      stale name in `log-highlighter.def`)
- [x] 4.2 `ScanBuffer` returns no BOOKMARK match for `Start test End`, and one for `Start test`
      (verified with a throwaway harness that includes `Parser.cpp` so the file-static
      `ScanBuffer` is reachable, then calls it on a crafted buffer. The highlight, the panel
      mark and the Ctrl+Alt+W stop all derive from this list, so excluding the match excludes
      all three — that part is by construction, not observed in the editor.)
- [x] 4.3 A line ending `Start test` followed by trailing spaces still matches
      (also verified with a trailing tab; recorded `length` stays 10, the keyword's own length)
- [x] 4.4 A file whose last line is `Start test` with no trailing newline still matches
- [x] 4.5 Both a CRLF and an LF file behave the same
- [x] 4.6 `Start testX` does not match, and `prefix Start test` does — the anchor is the line end,
      not the line start
- [ ] 4.7 Confirm in Notepad++ itself: Ctrl+Alt+Q colours only the anchored lines, the Overview
      Panel shows one mark, and Ctrl+Alt+W visits only those lines

## 5. Archive

- [x] 5.1 Run `openspec validate add-bookmark-at-line-end --strict`
- [x] 5.2 Run `openspec archive add-bookmark-at-line-end`
- [x] 5.3 Run `openspec validate --specs` — zero failures
