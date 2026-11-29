## Context

The Custom Report framework landed in two changes on 2026-08-30:
`add-custom-report-framework` (the authoring surface, the engine, the result
dialog) and `add-report-debug-console` (`REPORT_DEBUG_MODE`, `Debug` / `Debugf`,
the `[engine]` breadcrumbs). A 633-line Chinese authoring guide followed on
2026-11-29.

It is the plugin's largest feature and its most self-contained one, because the
report firewall was built deliberately: `src/ReportApi.h` contains no
`windows.h`, no Scintilla and no `Parser.h`, and `config/CustomReports.h` is
included by `src/Report.cpp` alone. Everything crosses the boundary as
`std::string_view` and `int`.

That design is what makes removal mechanical rather than invasive. The coupling
to the rest of the plugin is small enough to enumerate:

| Touchpoint | Detail |
|---|---|
| `Plugin.cpp` includes | `Report.h`, `DebugConsole.h` |
| `Plugin.cpp` menu | `kMaxReports`, `ReportThunk<N>`, `FillReportThunks`, the per-report loop in `getFuncsArray` |
| `Plugin.cpp` cache | `buf.reportText` / `buf.reportIndex` reset in `InvalidateIfStale` |
| `Plugin.cpp` notifications | `ReportDebugEnabled()` guard in `SCN_MODIFIED`, the whole `NPPN_READY` case |
| `Plugin.h` | `reportText`, `reportIndex` fields of `BufferState` |
| `dllmain.cpp` | `CloseDebugConsole()` on `DLL_PROCESS_DETACH` |
| Project files | eight `ClCompile` / `ClInclude` entries |

Nothing else reads a report symbol. `ProgressDialog` is shared with Parse Log
and stays; `AhoCorasick.h` was written to be free of platform types so that
`ReportApi.h` could reuse it, but `Parser.cpp` built it first and still uses it
unchanged.

## Goals / Non-Goals

**Goals:**
- No report symbol, file, spec or documentation section left in the working tree
- The two remaining commands behave exactly as before
- The menu is a fixed three entries again, with no runtime sizing
- `DllMain` and the `NPPN_READY` path lose machinery they only ever served
  reports with

**Non-Goals:**
- Replacing reports with a narrower reporting feature — nothing takes their place
- Changing Parse Log, Next Bookmark, the Overview Panel or the scanner
- Removing `ProgressDialog`, which Parse Log needs on its own
- Preserving the feature behind a compile-time flag

## Decisions

### Decision: Delete the three capabilities rather than mark them withdrawn

`specs/` describes what the plugin does. A capability kept for sentiment is the
same defect the `log-patterns-config` constant inventory names: something that
presents itself as working while nothing reads it. All three specs are removed in
full and deleted from `openspec/specs/` at archive time.

**Alternative**: keep `custom-report` with a "withdrawn" note. Rejected — the
change history is where withdrawn features live, and this change is that record.

### Decision: Delete `config/CustomReports.h` rather than empty `CUSTOM_REPORTS[]`

The `custom-report` spec allows an empty table: the plugin loads normally and no
report menu items appear. That would hide the feature while keeping every line of
it compiled, which is the worst of both outcomes — the crash exposure stays, the
build cost stays, and the next reader cannot tell whether the file is live.

### Decision: Keep `ProgressDialog` untouched

Parse Log's two-phase dialog is the original consumer; the report engine was the
second. `SetProgressApplying` and the `PeekMessage` pump belong to Parse Log, so
the file loses nothing.

### Decision: Keep `AhoCorasick.h` and the sorted-match guarantee

The automaton identifies patterns by a caller-chosen integer and knows nothing
about rule tables — a shape adopted so `ctx.FindAll()` could reuse it. With
reports gone `Parser.cpp` is the only consumer, but the shape costs nothing and
the indirection is what keeps the scanner readable. The `scanner` spec's
`byteOffset` ordering guarantee stays: `BookmarkLinesFrom` and the Overview Panel
both depend on it.

Only the file's header comment changes, since it names `ReportApi.h` as the
reason the header stays platform-free.

### Decision: `dllmain.cpp` keeps `DllMain` rather than losing the file

With `CloseDebugConsole()` gone, `DLL_PROCESS_DETACH` has nothing to do. The
`g_hInstance` assignment on `DLL_PROCESS_ATTACH` still has to happen —
`OverviewPanel::Init()` needs it — so the file stays and the switch keeps a
single live case.

### Decision: The menu returns to a compile-time three entries

`getFuncsArray` currently sizes `g_funcItems` at runtime because the report count
is only known to `Report.cpp`. Without reports the count is 3, so the vectors,
the `kMaxReports` cap and the `std::integer_sequence` thunk generation all go.
The `bindShortcut` lambda stays — Parse Log and Next Bookmark still use it, and
it is what keeps the `_pShKey` pointers stable.

`<utility>` comes out of `Plugin.cpp` with `std::integer_sequence`.

### Decision: `SCN_MODIFIED` keeps `MarkAllBuffersStale`, drops its return value usage

The handler currently calls `MarkAllBuffersStale()` and uses the returned count
only to decide whether to print a breadcrumb. The function itself is still needed
— the bookmark cache must be invalidated across every tracked buffer, which is
the Replace-All-in-All-Opened-Documents case the `per-buffer-state` spec calls
out. The count becomes unused at the call site; the function keeps returning it
rather than growing a second signature for one caller.

### Decision: Delete the Chinese authoring guide

`docs/custom-report.zh-TW.md` documents nothing but this feature. Keeping it
would leave the repository explaining a command that no longer exists, in more
detail than the README explains the commands that do. It was merged on the same
day it is being removed, which is awkward but not a reason to keep a document
describing absent behavior — it remains in git history, as does the English
authoring guide inside `README.md`.

## Risks / Trade-offs

- [Risk] A user running a build with their own reports in `CustomReports.h` loses
  them on upgrade. Accepted — the file is user-edited by design, so their copy is
  theirs; the framework it compiles against is retrievable from git at `16bfa10`.
- [Trade-off] The plugin can no longer answer "what is in this log" in any way
  beyond colour and jump targets. That is the point of the change, not a
  side effect.
- [Trade-off] `AhoCorasick.h` keeps an indirection whose second consumer is gone.
  Cheaper than rewriting a working automaton to inline rule-table knowledge.
