# V0.1a.2 — Relative Cursor & Invisible Click

## Using Android Extended

Open **CHART TOOLS** or **PLOT COURSE**. The first time, a short outline
shows the **CLICK** area at the lower left. It disappears after 1.8 seconds.
A small translucent label appears while CLICK is held.

- Slide a thumb anywhere outside CLICK to move the cursor. Lift and start
  another stroke to reach any part of the screen. The cursor stays put.
- Press CLICK with the other thumb to hold the left mouse button at the
  cursor. Release it to finish a click or a drag. Either thumb can land first.
- Aim the cross at the map or the arrow at a panel or command bar button.
  This also works for controls under the CLICK area, including MAP CONTROLS.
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

## Contact ownership

SDL converts the window coordinates to logical pixels. The chart fills the
logical frame, 480 rows high. The half-open CLICK rectangle is
`0 <= x < 112`, `384 <= y < 480`. With a 2340 × 1080 drawable using the full
wide layout, `wide_screen_width` gives 1040 × 480. The corner then covers
252 × 216 output pixels. Scaling, letterboxing and device insets can change
this correspondence. The hit test and label share the same logical rectangle.

| Starts | Result until release or cancellation |
| --- | --- |
| One outside | Move by the change in logical position, 1:1, clamped to the frame. |
| One inside | Hold CLICK even if that thumb slides outside. |
| One inside and one outside | Hold and move. Lifting only the moving thumb allows another stroke while CLICK stays down. |
| Two outside | Freeze the cursor at the second down. Pan about the midpoint and zoom by the distance ratio. The last finger stays idle until lifted. |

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
Run `build/extended/tests/sh_tests "[precision]"` for the touchpad cases and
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
5. Check the feel of the corner, thumb reach and possible conflicts with the
   Android Back gesture on the physical phone. These require hands-on testing.
