## REMOVED Requirements

The `report-debug-console` capability is removed in full. It existed so that a
report author could see what their parser was matching while writing it; with no
report authoring surface there is no author and nothing to print.
`src/DebugConsole.h` and `src/DebugConsole.cpp` are deleted, as are
`REPORT_DEBUG_MODE`, `REPORT_DEBUG_MAX_LINES`, `Debug`, `Debugf` and the
`[engine]` breadcrumbs. Every requirement below is withdrawn with no migration.

### Requirement: Debug mode flag
**Reason**: `REPORT_DEBUG_MODE` was defined in `config/CustomReports.h`, which is deleted. No console is created under any build configuration.

**Migration**: None.

### Requirement: Debug flag is readable by the engine
**Reason**: `ReportDebugEnabled()` existed in `src/Report.h` so `Plugin.cpp` could act on the flag without including `config/CustomReports.h`. Both headers are deleted and `Plugin.cpp` no longer includes either.

**Migration**: None.

### Requirement: Console allocated at Notepad++ startup
**Reason**: The `NPPN_READY` case in `Plugin.cpp` existed solely to call `OpenDebugConsole()`. It is deleted, so the plugin no longer handles `NPPN_READY` at all.

**Migration**: None.

### Requirement: Console close box disabled
**Reason**: `DeleteMenu(SC_CLOSE)` and the console control handler guarded against `CTRL_CLOSE_EVENT` terminating Notepad++. With no console allocated, the hazard they guarded against cannot arise.

**Migration**: None.

### Requirement: Debug output API
**Reason**: `Debug` and `Debugf` are declared in `src/ReportApi.h`, which is deleted. No plugin code calls either.

**Migration**: None.

### Requirement: String views print with %s
**Reason**: The `%s` handling for `std::string_view`, `std::string` and `const char*` existed because every extraction helper returned a `string_view`. Those helpers are deleted with the authoring surface.

**Migration**: None.

### Requirement: Debug output cannot crash the editor
**Reason**: `Debugf` was a variadic template rather than C varargs so that a mismatched conversion printed `<!bad-arg>` instead of dereferencing an integer. With no debug output path, the failure mode it prevented no longer exists.

**Migration**: None.

### Requirement: Output throttling
**Reason**: `REPORT_DEBUG_MAX_LINES` capped author output per report run. There are no report runs and no author output.

**Migration**: None.

### Requirement: Engine breadcrumbs
**Reason**: `ReportEngineLog` and `ReportEngineLogW` traced the engine through a report run. The engine is deleted, and `Plugin.cpp` drops the only breadcrumb it emitted itself.

**Migration**: None.

### Requirement: Stale flag is observable
**Reason**: The `SCN_MODIFIED` handler printed one line when `stale` transitioned from `false` to `true`. The handler keeps the `MarkAllBuffersStale()` call — the `per-buffer-state` capability still requires it — but no longer reports the transition anywhere.

**Migration**: None. The `stale` flag continues to behave as `per-buffer-state` specifies; it is simply no longer observable from inside the running editor.

### Requirement: Console output encoding
**Reason**: The conversion from the document code page to UTF-16 before `WriteConsoleW` existed for console output only.

**Migration**: None.
