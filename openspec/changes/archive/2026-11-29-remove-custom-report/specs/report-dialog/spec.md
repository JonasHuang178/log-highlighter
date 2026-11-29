## REMOVED Requirements

The `report-dialog` capability is removed in full. It existed only to display
Custom Report output, which is removed in the same change, so every requirement
below is withdrawn with no migration. `src/ReportDialog.h` and
`src/ReportDialog.cpp` are deleted.

### Requirement: Modal report window
**Reason**: Nothing produces report text to display. The window's own message loop existed so that the Notepad++ accelerator table would not swallow keys destined for it; no remaining plugin window needs that.

**Migration**: None.

### Requirement: Read-only multiline text area
**Reason**: The `ES_MULTILINE` / `ES_READONLY` edit control and its `EM_SETLIMITTEXT` call were created by `ReportDialog.cpp`, which is deleted.

**Migration**: None.

### Requirement: Monospace rendering
**Reason**: The fixed-pitch font existed so that the aligned key columns produced by `ReportBuilder` would line up. Neither the builder nor the dialog remains.

**Migration**: None.

### Requirement: Copying report text
**Reason**: Selection, Ctrl+C and the right-click Copy and Select All commands belonged to the deleted edit control.

**Migration**: None.

### Requirement: Line endings in displayed text
**Reason**: The `\r\n` conversion was applied while writing report text into the edit control.

**Migration**: None.

### Requirement: Closing the dialog
**Reason**: There is no dialog to close. ESC is no longer handled by the plugin.

**Migration**: None.

### Requirement: Dialog caption and sizing
**Reason**: The caption carried the report title from `CUSTOM_REPORTS[]`, and the resize handler sized the edit control to the client area. Both are deleted.

**Migration**: None.
