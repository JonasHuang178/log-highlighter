# log-highlighter

A Notepad++ 64-bit plugin that colorizes log keywords and step markers on demand
(**Ctrl+Alt+Q**), with a clickable overview minimap of every match in the file
and keyboard navigation between bookmark keywords (**Ctrl+Alt+W**).

---

## Features

### Log Type — foreground color

Exact keyword match (case-sensitive). Applies a foreground color to the matched keyword.

| Keyword | Color | Shown in panel |
|---|---|---|
| `[ ERROR ]` | Red | yes |
| `[ WARN ]` | Golden yellow | no |
| `[ DEBUG ]` | Cornflower blue | no |

### Step Type — background color

Matches `<prefix><digits>` followed by a space or end-of-line.
Applies a background color from the prefix to the end of the line.

| Prefix | Valid examples | Invalid examples | Color | Shown in panel |
|---|---|---|---|---|
| `Step` | `Step1 `, `Step12 `, `Step123` | `Step `, `Stepname`, `Step1init` | Light green | no |

> Do not add a prefix that is another prefix followed only by digits — `Step123`
> alongside `Step`, say. The longer one can never match anything the shorter one
> misses, so it only produces a duplicate highlight over the same range.

The background is painted **under** the text, which also puts it on top of the
selection background Scintilla draws first — so where it is filled, a selection
would be invisible. The plugin therefore lifts it out of the way: the moment you
select text on a Step line, the background is removed over exactly the selected
range, and it comes back when the selection moves. The selection looks the same
there as it does anywhere else in the editor, and the background renders as the
colour you configured, fully opaque, the rest of the time.

`bgAlpha` is still there if you want a translucent background for its own sake,
but it no longer has anything to do with the selection.

### Bookmark Type — foreground color + Ctrl+Alt+W navigation

Exact keyword match (case-sensitive), colored the same way as a Log Type keyword,
but also usable as a jump target: **Ctrl+Alt+W** moves the caret to the next
bookmark line, wrapping back to the first one at the end of the file.

| Keyword | Color | Shown in panel | At line end |
|---|---|---|---|
| `Start test` | Magenta | yes | yes |

`atLineEnd` is what keeps a keyword from matching its own supersets. With it set,
`Start test` matches a line that ends there and ignores `Start test End`, so the
longer line is neither colored nor a jump target. Trailing spaces and tabs are
tolerated; anything else after the keyword fails the check. Leave the field out
and the keyword matches anywhere in the line, which is the behavior every rule
had before the field existed.

Ctrl+Alt+W is independent of Ctrl+Alt+Q: it scans for bookmark keywords itself
the first time you press it, so it works on a freshly opened file. Repeated
presses reuse that scan and cycle instantly; editing the document makes the next
press rescan. If there is nothing to jump to, the status bar says so and the
caret stays put.

### Overview Panel

A fixed-width strip rendered inside the Scintilla editor's non-client area (right edge).
It shows a proportional minimap of the entire document:

- Colored tick marks for every match where `showInPanel = true` in `LogPatterns.h`
- A viewport indicator box tracking the current viewport position (configurable color, border width, and visibility via `OverviewConfig.h`)
- **Click** anywhere on the panel to jump to that position in the document

Clicks snap to the nearest mark within `OVERVIEW_SNAP_RADIUS` lines (default 50,
in `config/OverviewConfig.h`), so a 1px mark in a 100 000-line file is still
easy to hit. Outside that radius the click falls back to a plain proportional
jump. The target line is centered in the viewport with the caret at line start.

Marks are built from the in-memory match list, not from Scintilla indicators,
so the panel always covers the whole document.

### Parse time display

After each **Ctrl+Alt+Q**, the Notepad++ status bar (bottom-left, where "Normal text file" appears) shows the total parse + render time:

| Duration | Format example |
|---|---|
| Under 60 seconds | `log-highlighter: parsed in 0.042 s` |
| 1 minute or more | `log-highlighter: parsed in 01:05.234` |
| 1 hour or more | `log-highlighter: parsed in 01:02:03.456` |

### Per-tab highlight state

Parse results are cached per open tab. Switching to another tab and back restores
that tab's Overview Panel marks instantly with no re-parse — Scintilla keeps the
in-editor highlights per buffer on its own. Closing a tab frees its match list.

Highlights are **not** refreshed automatically after you edit the document, and
opening a file never triggers a parse. **Ctrl+Alt+Q** is the only trigger.

---

## Usage

| Action | Result |
|---|---|
| **Ctrl+Alt+Q** | Scan the active document and apply all highlights |
| **Ctrl+Alt+W** | Jump to the next Bookmark keyword, centered in the viewport |
| **Plugins > log-highlighter > Parse Log** | Same as Ctrl+Alt+Q |
| **Plugins > log-highlighter > Next Bookmark** | Same as Ctrl+Alt+W |
| **Plugins > log-highlighter > About** | Show plugin version |

The two commands are independent — neither requires the other to have run first.
Each caches its own result per tab and rescans after you edit the document.

### Progress dialog

A modeless progress dialog appears on **every** parse and covers two phases:

| Phase | Label | Cancel |
|---|---|---|
| 1 — parsing | `Processing: N / M lines`, updated every 500 lines | available |
| 2 — applying highlights | `Applying highlights...` | hidden |

Parsing runs on the UI thread; the progress callback pumps messages with
`PeekMessage` every 500 lines, so the dialog keeps repainting and Cancel stays
clickable. The Notepad++ window is disabled for the duration of both phases to
block re-entrant Ctrl+Alt+Q presses.

Cancelling during phase 1 clears all highlights and the Overview Panel, leaving
the document in its original un-highlighted state and writing no timing to the
status bar. Phase 2 cannot be cancelled — it blocks until every match is filled.

---

## Installation

1. Build the project in **Release x64** (see [Build](#build))
2. Copy `log-highlighter.dll` to:
   ```
   %APPDATA%\Notepad++\plugins\log-highlighter\log-highlighter.dll
   ```
3. Restart Notepad++

---

## Build

**Requirements**

- Visual Studio 2022 (MSVC v143)
- Windows SDK 10.0
- Target: x64 only (Notepad++ 64-bit)

**Steps**

1. Open `log-highlighter\log-highlighter.sln`
2. Select configuration **Release | x64**
3. Build → output is `x64\Release\log-highlighter.dll`

---

## Customization

Edit **`config/LogPatterns.h`** (keywords, colors) or **`config/OverviewConfig.h`**
(panel appearance) and rebuild. No other files need to change.

### Add a Log Type keyword

```cpp
static const LogTypeRule LOG_TYPE_RULES[] = {
    { "[ ERROR ]",  MAKE_BGR(220,   0,   0), true  },  // red          — shown in panel
    { "[ WARN ]",   MAKE_BGR(200, 160,   0), false },  // golden yellow
    { "[ DEBUG ]",  MAKE_BGR( 70, 150, 255), false },  // cornflower blue
    { "[ INFO ]",   MAKE_BGR(  0, 180,   0), false },  // green  ← add here
};
```

Fields:

| Field | Type | Description |
|---|---|---|
| `keyword` | `const char*` | Exact UTF-8 string to match (case-sensitive) |
| `textColor` | `COLORREF` | Foreground color — use `MAKE_BGR(r, g, b)` |
| `showInPanel` | `bool` | `true` = show tick mark in Overview Panel |

### Add a Step Type prefix

```cpp
static const StepTypeRule STEP_TYPE_RULES[] = {
//   prefix     bgColor                  showInPanel  bgAlpha
    { "Step",   MAKE_BGR(180, 230, 180), false,       140 },  // light green
    { "Phase",  MAKE_BGR(180, 210, 255), false,       140 },  // light blue ← add here
};
```

Fields:

| Field | Type | Description |
|---|---|---|
| `prefix` | `const char*` | Literal text before the digit sequence, e.g. `"Step"` |
| `bgColor` | `COLORREF` | Background color — use `MAKE_BGR(r, g, b)` |
| `showInPanel` | `bool` | `true` = show tick mark in Overview Panel |
| `bgAlpha` | `int` | Background opacity, 0–255. Defaults to `255`, which renders `bgColor` exactly. Lower values blend with what is behind and come out lighter. Does not affect selection visibility |

Match rule: `<prefix>` + one or more digits + (space or end-of-line).
The highlighted range runs from the start of the prefix to the end of the line.

### Add a Bookmark keyword

```cpp
static const BookmarkRule BOOKMARK_RULES[] = {
//   keyword        textColor                showInPanel  atLineEnd
    { "Start test", MAKE_BGR(200,   0, 180), true,        true  },  // magenta
    { "End test",   MAKE_BGR(  0, 180, 180), true,        true  },  // teal ← add here
};
```

Fields:

| Field | Type | Description |
|---|---|---|
| `keyword` | `const char*` | Exact UTF-8 string to match (case-sensitive) |
| `textColor` | `COLORREF` | Foreground color — use `MAKE_BGR(r, g, b)` |
| `showInPanel` | `bool` | `true` = show tick mark in Overview Panel |
| `atLineEnd` | `bool` | `true` = match only when nothing but spaces or tabs follow the keyword on that line. Defaults to `false`, so a three-value entry still compiles and still matches mid-line |

Every entry here is also a **Ctrl+Alt+W** jump target — all bookmark rules share
one navigation cycle, ordered by position in the document. A line rejected by
`atLineEnd` is not a jump target either: the highlight, the panel mark and the
navigation stop all come from the same match list.

### Overview Panel appearance

Edit **`config/OverviewConfig.h`** and rebuild.

| Constant | Default | Description |
|---|---|---|
| `OVERVIEW_PANEL_WIDTH` | `14` | Panel strip width in pixels |
| `OVERVIEW_MARK_MIN_H` | `1` | Minimum mark height in pixels |
| `OVERVIEW_SNAP_RADIUS` | `50` | Click snap radius in document lines (0 = disable) |
| `OVERVIEW_VIEWPORT_BORDER_VISIBLE` | `true` | Show the viewport indicator box (`false` = hidden entirely) |
| `OVERVIEW_VIEWPORT_COLOR` | `RGB(130, 130, 130)` | Viewport box border color |
| `OVERVIEW_VIEWPORT_BORDER_WIDTH` | `1` | Viewport box border pen width in pixels |
| `OVERVIEW_VIEWPORT_BG_COLOR` | `CLR_NONE` | Viewport box fill color (`CLR_NONE` = system scrollbar color) |

The panel background is not configurable. It is painted with the system color
`COLOR_BTNFACE` so the strip reads as one surface with the scrollbar to its left,
and follows your Windows theme without a rebuild.

### Color macro

```cpp
MAKE_BGR(red, green, blue)   // each channel 0–255
```

### Update version / About text

Edit **`config/AboutInfo.h`** and rebuild.

---

## Project Structure

```
log-highlighter/
├── log-highlighter.sln
├── log-highlighter.vcxproj
├── log-highlighter.vcxproj.filters
├── log-highlighter.def
├── external/                     ← Notepad++ & Scintilla API headers (do not modify)
│   ├── PluginInterface.h
│   ├── Scintilla.h
│   └── SciLexer.h
├── config/                       ← user-editable settings
│   ├── LogPatterns.h             ← keywords, colors, panel visibility
│   ├── OverviewConfig.h          ← panel width, mark height, snap radius, colors
│   └── AboutInfo.h               ← plugin name, version, about text
└── src/                          ← implementation
    ├── dllmain.cpp
    ├── Plugin.h / Plugin.cpp     ← Notepad++ API exports, per-buffer caches
    ├── Parser.h / Parser.cpp     ← document snapshot + rule-table scan
    ├── AhoCorasick.h             ← multi-pattern automaton (no platform types)
    ├── log-highlighter.h / .cpp  ← Scintilla indicator styles & bulk fill
    ├── OverviewPanel.h / .cpp    ← non-client-area minimap panel
    └── ProgressDialog.h / .cpp   ← modeless two-phase progress window
```

### Key implementation notes

- **Scanner** (`Parser.cpp`, `AhoCorasick.h`): the automaton lives in
  `AhoCorasick.h`, identifies patterns by a caller-chosen integer, and knows
  nothing about rule tables. `Parser.cpp` builds one once per process from `LogPatterns.h`
  and maps indices back to rule tables through contiguous per-table bases, the
  same scheme used for indicator bases. Scanning is a single O(N) pass regardless
  of pattern count. `SnapshotDocument` copies the document into a local buffer
  before any scan, so a scan survives edits made while a progress callback is
  pumping messages.

- **Independent commands** (`Plugin.cpp`): Parse Log and Next Bookmark each fill
  their own per-buffer cache on first use; neither is a precondition for the
  other. `SCN_MODIFIED` sets a single `stale` flag that invalidates the
  offset-dependent cache on next use — it never starts a scan itself. Parse Log
  fills the bookmark cache as a free side effect of its own scan, which creates
  no dependency in either direction.

- **Bulk indicator fill** (`log-highlighter.cpp`): each `SCI_INDICATORFILLRANGE`
  normally fires an `SCN_MODIFIED(CHANGEINDICATOR)` notification back to
  Notepad++ over a synchronous `SendMessage` round-trip (~120 µs). At 64 k
  matches that alone costs 7+ seconds, so `ApplyHighlights` masks
  `SC_MOD_CHANGEINDICATOR` out of the mod-event mask for the duration of the
  fill and restores it afterwards.

- **Indicator layout** (`log-highlighter.cpp`): indicator indices start at 11 to
  clear Notepad++'s built-ins (0–10, including Smart Highlight at 8). The three
  rule tables are laid out back to back — Log Type, then Step Type, then
  Bookmark — with each base derived at compile time from the previous table's
  `sizeof`, so adding a rule shifts the later ranges automatically.

- **Bookmark navigation** (`Plugin.cpp`): `NextBookmark` scans for itself when
  its cache is empty, picks the first bookmark line past the caret (wrapping to
  the first match otherwise), and centers it via the same deferred
  `SetTimer(10ms)` trick the Overview Panel uses — a direct scroll from the
  command handler gets overridden by Notepad++ afterwards. The scan goes through
  `ParseDocument` rather than a bookmark-only pass because Aho-Corasick costs the
  same either way, so filtering afterwards is free.

- **Per-buffer state** (`Plugin.cpp`): caches are keyed by NPP buffer ID.
  `NPPN_BUFFERACTIVATED` rebuilds the Overview Panel from the cached match list;
  `NPPN_FILEBEFORECLOSE` drops the whole entry. No parse or scan is ever
  triggered by a notification. Editing leaves `matches` alone so the panel still
  restores something on tab switch — the same trade the editor's own indicators
  make — while the bookmark cache is dropped.

- **Selection lift** (`Plugin.cpp`, `log-highlighter.cpp`): Scintilla paints the
  selection background with the line's text background, then draws `under`
  indicators over it, so an opaque Step background hides the selection
  completely. `SyncSelectionMask` runs on `SCN_UPDATEUI`, compares
  `SCI_GETSELECTIONSTART` / `SCI_GETSELECTIONEND` against the range recorded in
  `BufferState.selMaskStart` / `selMaskEnd`, and on a change refills the old
  range from the match list (`RefillStepRange`) before clearing the new one
  (`ClearStepRange`). Only Step indicators are touched — Log Type and Bookmark
  use `INDIC_TEXTFORE` and never covered anything. The comparison is what keeps
  it cheap: `SCN_UPDATEUI` also fires on scrolling and caret movement, and those
  leave the extent unchanged, so they return immediately. Both helpers mask out
  `SC_MOD_CHANGEINDICATOR` the same way `ApplyHighlights` does. Only the main
  selection's extent is tracked, as one span, so a rectangular or multi-caret
  selection lifts the background across its gaps too. The recorded range is
  reset — without refilling — in three places: `MarkAllBuffersStale`, where an
  edit has shifted every offset after it; and the Parse Log success and
  cancelled paths, where `ApplyHighlights` or `ClearAllHighlights` has already
  put every background into a known state.

- **Overview Panel** (`OverviewPanel.cpp`): Implemented via Win32 window
  subclassing of the Scintilla HWND (`WM_NCCALCSIZE` / `WM_NCPAINT`).
  No separate child window is created; the panel strip is carved out of
  Scintilla's non-client area.

- **Progress dialog** (`ProgressDialog.cpp`): Modeless `WS_POPUP` window with a
  fixed size (`WM_GETMINMAXINFO`). Everything runs on the UI thread — no worker
  thread. The parse progress callback drains the message queue with
  `PeekMessage` every 500 lines, which is what keeps the window painted and
  Cancel clickable. `SetProgressApplying` switches the label for phase 2 and
  hides Cancel, then forces a repaint via `UpdateWindow` before the apply loop
  blocks the thread. `EnableWindow(hNpp, FALSE)` prevents re-entrant Ctrl+Alt+Q.
