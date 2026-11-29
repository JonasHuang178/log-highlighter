#pragma once
#include "../external/PluginInterface.h"
#include "Parser.h"
#include <vector>

extern NppData    g_nppData;
extern HINSTANCE  g_hInstance;

// Returns the HWND of the currently active Scintilla view.
HWND GetCurrentScintilla();

// ---------------------------------------------------------------------------
//  BufferState - per-buffer scan caches, keyed by NPP buffer ID.
//
//  Parse Log (Ctrl+Alt+Q) and Next Bookmark (Ctrl+Alt+W) are independent
//  commands: each fills its own cache on first use and neither requires the
//  other to have run. `stale` is set by SCN_MODIFIED and is the single
//  invalidation signal shared by both.
// ---------------------------------------------------------------------------
struct BufferState
{
    // Ctrl+Alt+Q — drives indicators and the Overview Panel.
    std::vector<Match> matches;
    bool               highlightActive = false;

    // Ctrl+Alt+W — 0-based Scintilla line numbers of bookmark matches.
    std::vector<int>   bookmarkLines;
    bool               bookmarksCached = false;

    // Byte range where Step backgrounds are currently lifted so that the
    // selection underneath stays visible. -1 means nothing is lifted.
    intptr_t           selMaskStart = -1;
    intptr_t           selMaskEnd   = -1;

    // Set by SCN_MODIFIED on text insert/delete.
    bool               stale = false;
};

// Returns the BufferState for the currently active NPP buffer, creating it on
// first access.
BufferState& CurrentBuffer();

// If the buffer has been edited since its caches were filled, drops the
// bookmark cache — whose correctness depends on byte offsets — and clears the
// flag.
//
// `matches` is deliberately left alone: Parse Log always rescans anyway, and
// keeping it means the Overview Panel still restores something on tab switch
// instead of going blank after an unrelated keystroke.
void InvalidateIfStale(BufferState& buf);
