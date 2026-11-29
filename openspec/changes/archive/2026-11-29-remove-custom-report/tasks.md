## 1. Delete the report source files

- [x] 1.1 Delete `src/ReportApi.h` (the authoring surface)
- [x] 1.2 Delete `src/Report.h` and `src/Report.cpp` (the engine)
- [x] 1.3 Delete `src/ReportDialog.h` and `src/ReportDialog.cpp` (the result window)
- [x] 1.4 Delete `src/DebugConsole.h` and `src/DebugConsole.cpp` (the debug console)
- [x] 1.5 Delete `config/CustomReports.h` (the report table)

## 2. Unwire Plugin.h

- [x] 2.1 Delete `reportText` and `reportIndex` from `struct BufferState`
- [x] 2.2 Rewrite the `BufferState` comment block — two independent commands, not three
- [x] 2.3 Drop `#include <string>` if `std::wstring` was its only user

## 3. Unwire Plugin.cpp

- [x] 3.1 Delete `#include "Report.h"` and `#include "DebugConsole.h"`
- [x] 3.2 Delete `#include <utility>` (only `std::integer_sequence` needed it)
- [x] 3.3 Rewrite the `g_funcItems` / `g_shortcutKeys` comment — the menu is no longer sized at runtime
- [x] 3.4 Fix the `g_bufferStates` comment — it credits "bookmark navigation and reports"
- [x] 3.5 Delete the `reportText` / `reportIndex` reset from `InvalidateIfStale` and update its comment
- [x] 3.6 Delete `kMaxReports`, `ReportThunk<N>` and `FillReportThunks` with their banner comment
- [x] 3.7 In `getFuncsArray`, drop the thunk array, `CustomReportCount()` and the runtime `total`; size the menu to a fixed 3
- [x] 3.8 In `getFuncsArray`, delete the per-report menu loop
- [x] 3.9 In the `SCN_MODIFIED` handler, delete the `ReportDebugEnabled()` breadcrumb block and keep the `MarkAllBuffersStale()` call; update the comment that says "no report is ever started"
- [x] 3.10 Delete the whole `NPPN_READY` case (console allocation and its breadcrumb)

## 4. Unwire dllmain.cpp

- [x] 4.1 Delete `#include "DebugConsole.h"` and the `CloseDebugConsole()` call
- [x] 4.2 Reduce `DLL_PROCESS_DETACH` to a bare `break` and drop the loader-lock comment

## 5. Update the project files

- [x] 5.1 Remove the three `ClCompile` entries (`Report.cpp`, `ReportDialog.cpp`, `DebugConsole.cpp`) from `log-highlighter.vcxproj`
- [x] 5.2 Remove the five `ClInclude` entries (`ReportApi.h`, `Report.h`, `ReportDialog.h`, `DebugConsole.h`, `config\CustomReports.h`) from `log-highlighter.vcxproj`
- [x] 5.3 Remove the matching eight entries from `log-highlighter.vcxproj.filters`
- [x] 5.4 Keep `/utf-8` in `AdditionalOptions` — it is correct for any source file, not a report-specific setting

## 6. Update AhoCorasick.h

- [x] 6.1 Rewrite the header comment that names `ReportApi.h` as the reason the file stays free of platform types

## 7. Update README.md

- [x] 7.1 Rewrite the intro paragraph — two shortcuts, not three
- [x] 7.2 Delete the "Custom Report — write your own parser" feature section
- [x] 7.3 Delete the Ctrl+Alt+E row and the `<report name>` row from the Usage table, and fix the sentence about "three commands"
- [x] 7.4 Fix the "Per-tab highlight state" section if it refers to report caching
- [x] 7.5 In Customization, drop `config/CustomReports.h` from the opening sentence
- [x] 7.6 Delete the "Write your own report" section in full, including `ReportContext`, `ReportBuilder`, the string-helper table, Guarantees and Hazards
- [x] 7.7 Delete the "Debugging a report" section in full, including the debug-console constants and the Visual Studio attach procedure
- [x] 7.8 In "Project Structure", delete the five report entries from the tree
- [x] 7.9 In "Key implementation notes", delete the "Report firewall", "Report progress", "No crash guard", "Debug console", "`Debugf` is a variadic template", "Debug flag is read at runtime" and "Report menu wiring" bullets
- [x] 7.10 In "Key implementation notes", rewrite the "Independent commands" bullet for two commands, and the "Scanner" bullet where it credits `ReportApi.h` reuse

## 8. Remove the standalone guide

- [x] 8.1 Delete `docs/custom-report.zh-TW.md`
- [x] 8.2 Delete `docs/` if nothing else lives there

## 9. Archive and sync the specs

- [x] 9.1 Run `openspec validate 2026-11-29-remove-custom-report --strict` and fix any delta errors
- [x] 9.2 Apply the spec changes by hand, then run `openspec archive 2026-11-29-remove-custom-report --skip-specs`
      (`openspec archive` refuses a capability whose every requirement is removed: it rebuilds the
      spec, finds zero requirements, reports `Spec must have at least one requirement` and aborts
      without writing anything. The three specs are therefore deleted directly and the
      `per-buffer-state` delta applied by hand, which is the same end state the sync would have
      produced.)
- [x] 9.3 Confirm `openspec/specs/custom-report/`, `report-dialog/` and `report-debug-console/` are gone
- [x] 9.4 Confirm `openspec/specs/per-buffer-state/spec.md` no longer mentions a report cache
- [x] 9.5 Edit `openspec/specs/scanner/spec.md` Purpose — the scanner is no longer reused by the report framework
- [x] 9.6 Run `openspec validate --specs` — zero failures, as `spec-document-structure` requires after every archive

## 10. Verify

- [x] 10.1 `grep -ri "report\|debugconsole\|Debugf" src/ config/ *.vcxproj*` returns only the incidental uses in `Parser.cpp` ("AC reports a match")
- [x] 10.2 Build Release x64 — clean, no unresolved externals, no unused-include warnings
      (clean rebuild passes, six translation units; remaining warnings are pre-existing:
      C4312 in `ProgressDialog.cpp` and LNK4070 from the stale name in `log-highlighter.def`)
- [ ] 10.3 Plugins > log-highlighter shows exactly three items: Parse Log, Next Bookmark, About
- [ ] 10.4 Ctrl+Alt+E does nothing (no command bound)
- [ ] 10.5 Ctrl+Alt+Q on a log file: highlights, panel marks and status-bar timing unchanged
- [ ] 10.6 Ctrl+Alt+W cycles bookmarks and wraps at end of file
- [ ] 10.7 Edit the document, then Ctrl+Alt+W — rescans and targets current lines
- [ ] 10.8 No console window appears at Notepad++ startup
