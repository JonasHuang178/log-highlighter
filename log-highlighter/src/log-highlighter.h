#pragma once
#include <windows.h>
#include <vector>
#include "Parser.h"

// Configure all indicator styles and colors based on rules in config/LogPatterns.h.
// Called once per ParseLog() before scanning.
void InitStyles(HWND hScintilla);

// Clear all Log Type and Step Type indicators across the entire document.
void ClearAllHighlights(HWND hScintilla);

// Apply all match results to Scintilla, then force an immediate repaint.
void ApplyHighlights(HWND hScintilla,
                     const std::vector<Match>& matches);

// ---------------------------------------------------------------------------
//  Step background vs. the selection
//
//  A Step background is an indicator drawn under the text, which puts it on
//  top of the selection background Scintilla paints first — so wherever it is
//  filled, the selection is invisible. These two lift it out of the way of the
//  current selection and put it back afterwards.
//
//  Only Step indicators are touched. Log Type and Bookmark use INDIC_TEXTFORE,
//  which paints no background and never hid anything.
// ---------------------------------------------------------------------------

// Clears Step backgrounds over [start, start + len).
void ClearStepRange(HWND hScintilla, intptr_t start, intptr_t len);

// Refills Step backgrounds for every match overlapping [start, end).
void RefillStepRange(HWND                      hScintilla,
                     const std::vector<Match>& matches,
                     intptr_t                  start,
                     intptr_t                  end);
