#pragma once
#ifndef LOG_PATTERNS_H
#define LOG_PATTERNS_H

#include <windows.h>

// -----------------------------------------------------------------------------
//  Color helper macro: converts RGB to Scintilla's BGR format.
//  Usage: MAKE_BGR(red, green, blue)
// -----------------------------------------------------------------------------
#define MAKE_BGR(r, g, b) \
    ( ((COLORREF)(b) << 16) | ((COLORREF)(g) << 8) | (COLORREF)(r) )


// -----------------------------------------------------------------------------
//  Log Type Rules
//
//  Match      : exact string match (case-sensitive)
//  Range      : the keyword itself gets the text color applied
//
//  Fields:
//    keyword     - target string (UTF-8)
//    textColor   - foreground color in the editor, use MAKE_BGR(R, G, B)
//    showInPanel - show a colored mark in the Overview Panel (true/false)
// -----------------------------------------------------------------------------
struct LogTypeRule {
    const char* keyword;
    COLORREF    textColor;
    bool        showInPanel;
};

static const LogTypeRule LOG_TYPE_RULES[] = {
//   keyword        textColor                  showInPanel
    { "[ ERROR ]",  MAKE_BGR(220,   0,   0),   true  },  // red     — shown in panel
    { "[ WARN ]",   MAKE_BGR(200, 160,   0),   false },  // golden yellow
    { "[ DEBUG ]",  MAKE_BGR( 70, 150, 255),   false },  // cornflower blue
};


// -----------------------------------------------------------------------------
//  Step Type Rules
//
//  Match      : prefix + one-or-more digits + space
//    OK : "Step1 "  "Step12 "  "Step123 "
//    NG : "Stepname"  "Step1init"  "Step " (no digits)
//
//  Range      : from the start of prefix to end-of-line (excluding the newline)
//
//  Fields:
//    prefix      - literal text before the digit sequence (UTF-8), e.g. "Step"
//    bgColor     - background color in the editor, use MAKE_BGR(R, G, B)
//    showInPanel - show a colored mark in the Overview Panel (true/false)
//    bgAlpha     - how opaque that background is, 0-255. The background is
//                  painted under the text and therefore on top of the
//                  selection, so anything below 255 is what lets a selection
//                  on these lines stay visible. 255 renders bgColor exactly
//                  and makes the selection invisible; lower values blend with
//                  whatever is behind, so the color looks lighter.
// -----------------------------------------------------------------------------
struct StepTypeRule {
    const char* prefix;
    COLORREF    bgColor;
    bool        showInPanel;
    int         bgAlpha = 140;
};

static const StepTypeRule STEP_TYPE_RULES[] = {
//   prefix   bgColor                  showInPanel  bgAlpha
    { "Step",  MAKE_BGR(180, 230, 180), false,       140 },  // light green background
};


// -----------------------------------------------------------------------------
//  Bookmark Rules
//
//  Match      : exact string match (case-sensitive), same as LogTypeRule
//  Range      : the keyword itself gets the text color applied
//  Navigation : Ctrl+Alt+W jumps to the next match, cycling through all
//
//  Fields:
//    keyword     - target string (UTF-8)
//    textColor   - foreground color in the editor, use MAKE_BGR(R, G, B)
//    showInPanel - show a colored mark in the Overview Panel (true/false)
// -----------------------------------------------------------------------------
struct BookmarkRule {
    const char* keyword;
    COLORREF    textColor;
    bool        showInPanel;
};

static const BookmarkRule BOOKMARK_RULES[] = {
//   keyword        textColor                  showInPanel
    { "Start test", MAKE_BGR(200,   0, 180),   true  },  // magenta — shown in panel
};

#endif // LOG_PATTERNS_H
