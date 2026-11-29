## Context

The previous change made Step backgrounds translucent so the selection beneath
could show through. Reported result: no visible difference. The leading
whitespace before a Step keyword selects normally — grey, as the editor draws it
— and the selected text inside the Step range shows nothing. The indicator's
own extent is what you can see.

That is consistent with how the blend works. Scintilla composites the
indicator's colour over what is already on the line at `bgAlpha / 255`, so the
selection survives at `(255 - bgAlpha) / 255` strength. At 140 that is 45 % of a
selection colour, blended under 55 % of a colour chosen to be clearly visible.
The arithmetic that makes the background readable is the arithmetic that makes
the selection unreadable.

So the previous change is being replaced rather than tuned. Its `bgAlpha` field
survives as a knob; its default goes back to the opaque value it had before.

## Goals / Non-Goals

**Goals:**
- A selection on a Step line looks exactly like a selection anywhere else
- The configured background colour renders exactly when nothing is selected
- No parse, scan or cache fill is triggered by a notification — only indicator
  work
- The lifted range cannot survive into a state where its offsets are wrong

**Non-Goals:**
- Per-range handling of rectangular and multi-caret selections (see below)
- Touching Scintilla settings owned by Notepad++, such as the selection layer
- Changing Log Type or Bookmark rendering, which use `INDIC_TEXTFORE` and never
  covered anything

## Decisions

### Decision: Lift the indicator, do not blend with it

Two mechanisms can make the selection visible on a Step line: composite the
selection with the background, or do not paint the background where the
selection is. The first was tried and is what this change replaces. The second
is exact by construction — there is no indicator in the selected range, so
Scintilla draws the selection with nothing on top of it.

The cost is state: the plugin now has to remember what it lifted, and put it
back. That is two integers per buffer and one comparison per `SCN_UPDATEUI`.

### Decision: `SCN_UPDATEUI` may do indicator work

The standing rule — that a notification flags or repaints and nothing else —
was written against parsing: no notification may scan the document or fill a
cache. Lifting an indicator over a known byte range is neither. It touches no
match list, reads no document text, and its cost does not grow with the file.

The guard that keeps it cheap is the comparison: `SCN_UPDATEUI` fires on
scrolling and caret movement as well as selection changes, and all of those
leave the selection range unchanged, so they return immediately. During a mouse
drag the range does change on every event, and each event costs one clear over
the new range plus one refill walk over the old one.

`SC_MOD_CHANGEINDICATOR` is masked out for both, the same trick
`ApplyHighlights` uses: without it, every fill would make a synchronous
round-trip to Notepad++.

### Decision: Track the main selection as one span

`SCI_GETSELECTIONSTART` and `SCI_GETSELECTIONEND` give the extent of the
selection as a single range. For a rectangular or multi-caret selection that
extent includes the gaps between the selected pieces, so the Step background is
lifted there too — those lines lose their green while the selection is active.

Handling each range separately would need `SCI_GETSELECTIONS` and a loop, and
the refill would have to cover a set of ranges rather than one span. Rejected
for now: the shape being optimised for is a reader dragging across a log line,
and a wrong refill in the multi-range case would leave the document visually
wrong until the next Ctrl+Alt+Q. One span is the version whose failure mode is
cosmetic.

### Decision: Refill from the match list, not from a saved pixel state

`RefillStepRange` walks `buf.matches` and refills every Step match overlapping
the lifted range. The match list is the only authority on where backgrounds
belong, and it is already kept per buffer for the Overview Panel. Saving "what
was there" at lift time would be a second source of truth for the same fact.

The walk relies on `matches` being ordered by `byteOffset`, which the `scanner`
capability guarantees, so it stops as soon as it passes the end of the range.

### Decision: Forget the lifted range when offsets stop meaning anything

Three places reset it:

| Where | Why |
|---|---|
| `SCN_MODIFIED` marking buffers stale | An edit shifts every offset after it; the recorded range no longer describes the text it was taken from |
| Parse Log, success path | `ApplyHighlights` has just refilled every background, so nothing is lifted |
| Parse Log, cancelled path | `ClearAllHighlights` has removed every background |

On a stale buffer the range is dropped without refilling. The indicators still
on screen are stale for the same reason, and refilling at shifted offsets would
paint green over text that never matched — a worse outcome than a hole that the
next Ctrl+Alt+Q closes.

### Decision: `bgAlpha` stays, defaulting to 255

The field is no longer load-bearing, and deleting it would be defensible. It
stays because a translucent step background is a reasonable thing to want for
its own sake — a user layering it against a dark theme, say — and because
removing a configuration field one commit after adding it churns the file that
users edit. The default returns to 255, which is what the colour was chosen to
be.

## Risks / Trade-offs

- [Risk] Not verified by running it. The mechanism is deterministic in a way
  blending was not — where the indicator is absent, the selection cannot be
  covered — but the repaint behaviour during a fast drag can only be judged by
  dragging.
- [Risk] A refill that does not happen leaves a gap in the background until the
  next Parse Log. The paths that can skip it are the deliberate ones above.
- [Trade-off] Rectangular and multi-caret selections lift the background across
  their whole extent, gaps included.
- [Trade-off] `SCN_UPDATEUI` is no longer free. It is two integer comparisons
  when the selection has not changed, which covers every scroll and every caret
  move.
