# V0.1a.3 — Chart taps and engine orders

## Using Android Extended

Open **CHART TOOLS** or **PLOT COURSE**. The first time, a short outline
shows the **CLICK** area at the lower left. It disappears after 1.8 seconds.
A small translucent label appears while CLICK is held.

- Slide a thumb anywhere outside CLICK to move the cursor. Lift and start
  another stroke to reach any part of the screen. The cursor stays put.
- Press CLICK with the other thumb to hold the left mouse button at the
  cursor. Release it to finish a click or a drag. Either thumb can land first.
- Tap a **CHART TOOLS** button directly to select it. Tap **EXIT** in
  PLOT COURSE or **CONN** on the command bar to leave. The cursor stays
  where you were working. CONN keeps its original destination.
- The cursor and CLICK still work on the panel, including controls that you
  have moved into the reserved corner. A tap on open water never places a point.
- To pan or pinch, **start both fingers outside CLICK**. Crossing the corner
  later is safe. Lift both fingers before starting another gesture.

| Tool | With the cursor over the map |
| --- | --- |
| Pencil | Hold CLICK, move the cursor to draw, then release CLICK. |
| Line | Click each vertex. Click the last vertex again to finish. |
| Circle | Click the centre, then the edge. Click the centre again to cancel. |
| Ruler | Click both endpoints. Click the first endpoint again to cancel. |
| Mark | Click to place the selected symbol in the selected colour. |
| Note | Click the location, then use the normal text dialog. |
| Eraser | Aim at the highlighted drawing and click. |
| Plot course | Check the preview and click once per waypoint. Existing terrain and depth checks apply. |

## Engine orders on the telegraph

With Extended precise dials enabled on Android, hold the original engine
telegraph. Its yellow lever and label show the current order immediately.
Slide right to advance one order per 12 logical pixels or left to step
back. Vertical movement and finger speed do not change the step size.
Lift to confirm. Back or a cancelled drag discards the preview.

A short tap (under 0.3 seconds, within the usual four-pixel tolerance)
selects the original position under the finger on release. Holding still
or dragging less than a full step leaves the order unchanged.

| From left to right | Original telegraph codes |
| --- | --- |
| Back emergency, full, two thirds, one third | 6, 7, 8, 9 |
| Stop | 0 |
| Silent running (submerged only) | 10 |
| Ahead one third, two thirds, standard, full, flank | 1, 2, 3, 4, 5 |

On GAUGES, a thin arrow marks the selected lever position in both normal
and red light. The other panels use the original lever sprite. SILENT shares
the AHD 1/3 position, so check the label while selecting. A change between
diesels and electric motors during a drag invalidates the pending order.
The speedometer is read-only. Its needle shows actual speed and its log
shows distance. Physical mouse, wheel and Classic controls are unchanged.

## Contact ownership

SDL converts the window coordinates to logical pixels. The chart fills the
logical frame, 480 rows high. The half-open CLICK rectangle is
`0 <= x < 168`, `384 <= y < 480`. With a 2340 × 1080 drawable using the full
wide layout, `wide_screen_width` gives 1040 × 480. The corner then covers
378 × 216 output pixels. This adds 50% to the previous area. Scaling,
letterboxing and device insets can change this correspondence. The hit test and label share the same logical rectangle.

| Starts | Result until release or cancellation |
| --- | --- |
| One outside | Move 1:1, clamped to the frame. A tap starting and ending on the same eligible button activates it on release. |
| One inside | Hold CLICK even if that thumb slides outside. |
| One inside and one outside | Hold and move. Lifting only the moving thumb allows another stroke while CLICK stays down. |
| Two outside | Freeze the cursor at the second down. Pan about the midpoint and zoom by the distance ratio. The last finger stays idle until lifted. |

The default toolbox opens 30 logical pixels higher to keep its buttons
above CLICK. A moved panel uses its live button rectangles. CLICK retains
priority in its entire rectangle. A movement of more than four logical
pixels on either axis cancels a tap even if the contact returns to its
start. The cursor receives the full movement. A second contact cancels
tool selection. A direct exit can cancel an unfinished virtual press.

`ui::Mouse` assigns each SDL finger ID at contact start. A contact already
moving the cursor keeps any movement before the second down. Extra contacts
are ignored during a two-thumb operation. No timer decides between a click
and a pinch. Android can take over a system gesture near the edge. Start a
little inward if that happens. The separate floating ORDERS control still
accepts direct input. Keep it clear of the corner if you have moved it.

`Display::poll` filters SDL touch-generated mouse events in these modes.
`GameApp` passes the raw contacts to the GUI. `ChartStation` uses the
existing cursor sprites, live panel bounds, dialog controls, `ChartPointer`
and `ChartView`. Queued button and motion events retain their order even
when a stroke arrives between frames. Moving a map stroke onto a panel or
the bar cancels that stroke and keeps it from grabbing a control.

System cancellation, focus loss and a full input queue cancel the pending
virtual press. Dialogs and station changes release the touchpad. The chart
remembers the last cursor position between tools and modes for this session.
The cursor and contacts are transient. Save formats, simulation, graphics
assets, dependencies, Classic and the physical mouse controls are unchanged.

## Verification

Build Linux Debug with `-DSH_VARIANT=extended` as in [BUILD.md](../BUILD.md).
Run `build/extended/tests/sh_tests "[precision],[mobile3]"` for the touchpad cases and
`ctest --test-dir build/extended -j4 --output-on-failure` for regression
coverage. Without `SH_DATA`, the tests use synthetic data and skip checks
requiring original content. The SDL dummy driver checks the wide conversion,
mouse filtering and cancellation. The mission tests exercise the tools,
panels, routes, gesture ordering, interruption and return to normal input.

Use **Build Extended APK (experimental)** on `feature/mobile-touch-plotter`.
The workflow uploads `SilentHeritageExtended-debug.apk` and keeps the Android
version label `0.3.0-custom`. Each build may have a different debug signing key.
Back up saves before replacing a previous test installation.

### Galaxy S23 acceptance checklist

1. Try both orientations in landscape with Android gesture navigation.
   Verify the hint fades, the cross remains visible after lift and repeated
   strokes reach all four corners without a jump or trail.
2. Start a pinch just above and just right of CLICK. Cross the corner, pan,
   then lift in both orders. Verify the cursor stays fixed and the chart
   gains no mark or waypoint. Repeat starting inside CLICK and verify
   drawing works in either thumb order without zooming.
3. Select each tool, colour and symbol. Check the previews, drag the panel
   by its title and use Undo, Clear and MAP CONTROLS. Verify a note dialog
   returns to the same cursor position.
4. Plot a valid route and attempt to cross land. Check for duplicate points.
   Switch apps during a stroke, use Back and switch stations. Check for
   stuck presses and verify ordinary one-finger scrolling outside these modes.
5. Tap all seven tools, then start a drag on one and return to it. Verify
   the drag moves the cursor without selecting. Move the panel and repeat.
   Try direct EXIT and CONN with the cursor on the far side of the map.
6. On the gauges and the smaller navigation panels, hold the telegraph.
   Check its yellow lever and label, step both ways through STOP, release
   to confirm and try cancelling with Back. Check SILENT submerged. Drag
   on the speedometer and verify there is no selector or change of order.
7. Check the corner, thumb reach, label legibility and possible conflicts
   with Android system gestures on the physical phone.
