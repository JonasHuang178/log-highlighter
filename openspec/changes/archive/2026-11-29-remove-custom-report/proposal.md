## Why

The Custom Report framework is no longer wanted. It is the largest single
feature in the plugin — `src/ReportApi.h` alone is 971 lines, roughly a quarter
of the codebase — and it serves a different audience from the rest: highlighting
and navigation are used by anyone who opens a log, while reports are written by
someone willing to edit C++ and rebuild the plugin.

Three properties make it expensive to keep:

- **It ships without a crash guard.** Report functions are invoked directly with
  no SEH wrapper, so a stray pointer in author code takes down Notepad++ and
  every unsaved tab. The mitigation — every helper returning empty rather than
  reading out of range — only holds while the author stays on the provided API.
- **It carries its own parallel infrastructure.** A report authoring surface, a
  modal result window, a debug console with its own `printf` reimplementation,
  and a second encoding path all exist for this feature alone.
- **It is the source of most of the project's documentation weight.** Three of
  the twelve capability specs, about half of `README.md`, and a 633-line
  standalone guide describe reports rather than highlighting.

Removing it leaves the plugin as what its name says: a log highlighter with a
minimap and bookmark navigation.

## What Changes

- **Remove** the `custom-report` capability entirely — the authoring surface
  (`src/ReportApi.h`), the engine (`src/Report.h` / `src/Report.cpp`) and the
  user-editable report table (`config/CustomReports.h`)
- **Remove** the `report-dialog` capability entirely — `src/ReportDialog.h` /
  `src/ReportDialog.cpp`
- **Remove** the `report-debug-console` capability entirely —
  `src/DebugConsole.h` / `src/DebugConsole.cpp`, together with
  `REPORT_DEBUG_MODE`, `REPORT_DEBUG_MAX_LINES`, `Debug`, `Debugf` and the
  `[engine]` breadcrumbs
- **Remove** the per-report menu entries and the compile-time `ReportThunk<N>`
  dispatch, leaving a fixed three-item menu: Parse Log, Next Bookmark, About
- **Remove** the report cache from `BufferState`
- **Keep** `ProgressDialog`, which Parse Log uses on its own
- **Keep** `AhoCorasick.h` unchanged — `Parser.cpp` is now its only consumer,
  but the automaton never depended on the report framework
- **Update** `README.md` to describe the two remaining commands
- **Remove** `docs/custom-report.zh-TW.md`, which documents only this feature

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `custom-report`: capability removed in full
- `report-dialog`: capability removed in full
- `report-debug-console`: capability removed in full
- `per-buffer-state`: `BufferState` drops the report cache; `stale` now
  invalidates the bookmark cache alone

## Impact

- `src/ReportApi.h`, `src/Report.h`, `src/Report.cpp`, `src/ReportDialog.h`,
  `src/ReportDialog.cpp`, `src/DebugConsole.h`, `src/DebugConsole.cpp`,
  `config/CustomReports.h` — deleted
- `src/Plugin.h` — `BufferState` drops `reportText` and `reportIndex`
- `src/Plugin.cpp` — drops two includes, the thunk machinery, the report menu
  loop, the report cache reset in `InvalidateIfStale`, the `SCN_MODIFIED`
  breadcrumb and the `NPPN_READY` console handler; the menu becomes a fixed
  three entries
- `src/dllmain.cpp` — drops `CloseDebugConsole` and its include, leaving
  `DllMain` with nothing but the `g_hInstance` assignment
- `log-highlighter.vcxproj` / `.vcxproj.filters` — eight file entries removed
- `README.md` — report feature, usage row, authoring guide, debug-mode guide,
  project-structure entries and five implementation notes removed
- `docs/custom-report.zh-TW.md` — deleted
- `openspec/specs/custom-report/`, `openspec/specs/report-dialog/`,
  `openspec/specs/report-debug-console/` — deleted at archive time
- `openspec/specs/scanner/spec.md` — Purpose no longer claims the scanner is
  reused by the report framework
- Ctrl+Alt+E stops existing. Ctrl+Alt+Q and Ctrl+Alt+W are unaffected
- The feature remains retrievable from git history at `16bfa10`
