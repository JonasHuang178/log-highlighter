## REMOVED Requirements

The `custom-report` capability is removed in full. Every requirement below is
withdrawn for the same reason — the Custom Report framework is no longer wanted
— and shares the same migration: none. Ctrl+Alt+E stops existing, and nothing
replaces it. A user who wants the framework back can retrieve it from git
history at `16bfa10`.

The per-requirement notes record what each requirement specifically guaranteed,
so that a future reader can tell what was lost rather than only that something
was.

### Requirement: Custom Report command registration
**Reason**: No report table exists to register commands from. `config/CustomReports.h` is deleted and the menu returns to a fixed three entries: Parse Log, Next Bookmark, About.

**Migration**: None.

### Requirement: Ctrl+Alt+E shortcut
**Reason**: The shortcut was bound from the `shortcut` field of a `CUSTOM_REPORTS[]` entry. With the table gone no command claims Ctrl+Alt+E, leaving it free for Notepad++ or another plugin.

**Migration**: None.

### Requirement: Report function signature
**Reason**: `ReportFn` and the `void (const ReportContext&, ReportBuilder&)` contract are declared in `src/ReportApi.h`, which is deleted.

**Migration**: None.

### Requirement: CustomReport struct
**Reason**: `CustomReport` is declared in `src/ReportApi.h`, which is deleted. `Plugin.cpp` no longer reads `title`, `fn` or `shortcut` through the `Report.h` accessors.

**Migration**: None.

### Requirement: Document snapshot and string_view lifetime
**Reason**: The snapshot was taken by `src/Report.cpp` before invoking a report function. With no report function to invoke, nothing takes it. Parse Log keeps its own snapshot inside `ParseDocument`, which is governed by the `scanner` capability and unaffected.

**Migration**: None.

### Requirement: ReportContext document access
**Reason**: `ReportContext`, `Lines()`, `FindAll()`, `text`, `length`, `lineCount`, `fileName` and `filePath` are all declared in `src/ReportApi.h`, which is deleted.

**Migration**: None.

### Requirement: Hit fields
**Reason**: `Hit` is produced by `ReportContext::FindAll`, which no longer exists.

**Migration**: None.

### Requirement: Line iteration semantics
**Reason**: The 1-based, line-ending-stripped iteration contract applied to `ctx.Lines()` alone. Parse Log works in byte offsets and converts to lines through Scintilla, so no remaining code depends on it.

**Migration**: None.

### Requirement: String helpers
**Reason**: `After`, `Before`, `Between`, `Field`, `Trim`, `Contains`, `StartsWith`, `EndsWith`, `ToInt` and `ToDouble` exist in `src/ReportApi.h` for report authors only; no plugin code calls them.

**Migration**: None.

### Requirement: Helpers fail to empty and never read out of range
**Reason**: This was the mitigation for shipping without a crash guard. With no author code running inside the plugin there is nothing to protect, and the helpers it protected are deleted.

**Migration**: None.

### Requirement: ReportBuilder output API
**Reason**: `ReportBuilder`, `Section`, `Line`, `KV`, `KVf`, `AtLine` and `Blank` are declared in `src/ReportApi.h`, which is deleted.

**Migration**: None.

### Requirement: Per-section column alignment
**Reason**: Alignment was computed by `ReportBuilder` while rendering report text. No report text is produced.

**Migration**: None.

### Requirement: Generated report header
**Reason**: The title, file name and line count header was prepended by the engine in `src/Report.cpp`.

**Migration**: None.

### Requirement: Empty report output
**Reason**: `(no output)` was the engine's placeholder for a report function that emitted nothing.

**Migration**: None.

### Requirement: Report result caching and invalidation
**Reason**: The rendered-report cache is removed from `BufferState` — see the `per-buffer-state` delta in this change. `stale` continues to invalidate the bookmark line cache.

**Migration**: None.

### Requirement: Progress and cancellation during a report
**Reason**: Progress ticking and cancellation were driven by the `ReportApi.h` iterators through a `ProgressSink`. `ProgressDialog` itself is kept: Parse Log uses it for its own two phases, governed by the `progress-dialog` capability.

**Migration**: None.

### Requirement: Report output encoding
**Reason**: The `SCI_GETCODEPAGE` conversion to UTF-16 existed to render report text in the result dialog. The dialog is removed with the `report-dialog` capability.

**Migration**: None.

### Requirement: Source encoding for non-ASCII keywords
**Reason**: The UTF-8-with-BOM requirement applied to `config/CustomReports.h`, which is deleted. The project keeps `/utf-8` in `AdditionalOptions` — it is correct for any source file and is not a report-specific setting — but no spec now requires it.

**Migration**: None.

### Requirement: Shipped example reports
**Reason**: The three worked examples and the header comment stating the lifetime guarantee, the empty-on-failure contract, 1-based line numbering, the absent crash guard, the BOM requirement and the single-inclusion rule all lived in `config/CustomReports.h`, which is deleted.

**Migration**: None.

### Requirement: Report functions are isolated from plugin internals
**Reason**: The report firewall has nothing left to separate. `src/ReportApi.h` is deleted; `src/AhoCorasick.h` stays free of platform types because that is how it is written, not because an authoring surface depends on it.

**Migration**: None.

### Requirement: No crash guard
**Reason**: No author code is invoked, so the exposure this requirement documented is gone. This is the single largest reason the capability is removed rather than reduced: a stray pointer in a report function took down Notepad++ and every unsaved tab with it.

**Migration**: None.
