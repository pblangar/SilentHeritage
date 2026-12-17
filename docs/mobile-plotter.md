# Silent Heritage Mobile V0.1a — Plotter Precision

## Using the chart in Android Extended

Choose a mark, line, circle or ruler in TOOLS, or start plotting a course.
Touch the map and slide the cross into position. Lift to place **one point**.
A short tap uses the same offset. A second finger cancels the pending point
and lets you pan and zoom without losing points you have already placed.

| Tool | First lift | Further lifts |
| --- | --- | --- |
| Mark | Place the selected symbol and time | Place another mark |
| Line | Set the first vertex | Add a vertex, or finish on the last one |
| Circle | Set the centre | Set the radius, or cancel on the centre |
| Ruler | Set the origin | Finish the measurement, or cancel on the origin |
| Plot course | Request the first waypoint | Request the next waypoint |

The cross starts 40 logical pixels above the finger on the 480-row display.
Starting in the bottom 40 rows of the map puts it to the side towards the
middle of the screen. The offset direction stays fixed until lift. The
cross stops at the map edges. Move the panel away to reach points under it.
Android can reserve touches that start at a side edge for its Back gesture.
Those taps may arrive only on release, without a live preview.

## How it works

- `Display::poll` and `GameApp::feed` forward the SDL touch mouse source
  and system cancellation. `ui::Mouse` remembers if a second finger joined
  even if it lifted between frames.
- In `src/game/stations/chart_extended.cpp`, `ChartStation::tools_event`
  takes a plotting touch before the dialog handles a drag. `aim_at` uses
  viewport pixels. `draw_tool_overlays` draws the existing cross sprite
  and previews the shape or measurement without writing to the draft.
- On release, `ChartStation::click` receives the adjusted pixel. The existing
  `ChartView::screen_to_world`, `tools_click` and `add_waypoint` handle
  coordinates, annotations and route checks. The course preview uses the
  original rubber band and its own depth check. The route setter remains
  authoritative. The transient cross is never saved.
- The switch is `Features::chart_tools` plus Android touch mode and a
  finger press. A mouse, the Classic chart, target selection, pencil,
  notes and eraser keep their existing gestures. No new dependencies.

## Checks before acceptance

Build Linux Debug with `-DSH_VARIANT=extended` as in [BUILD.md](../BUILD.md).
Run `build/extended/tests/sh_tests "[precision]"` for the five gesture tests
and `ctest --test-dir build/extended -j4 --output-on-failure` for regression
coverage. Without `SH_DATA`, the tests use synthetic data and skip checks of
the original content. The gesture tests drive the GUI with the Android
pointer mode. Physical touch handling still needs a device check.

Run **Build Extended APK (experimental)** on the development branch in
GitHub Actions. Use the resulting `SilentHeritageExtended-debug.apk` with
a personal Silent Hunter 1.31 installation. The workflow generates a debug
key per build. A package signed by a different key may fail to update an
existing installation. Back up saves before replacing a test installation.

1. Try normal and wide layouts. Check that the cross is visible beside the
   fingertip, including near the top and the command bar. Move slowly,
   reverse direction and lift. Verify one point at the cross and no trail.
2. Check each row of the table. Watch the line, radius, range or course
   preview during adjustment. Verify a route over land is still rejected.
3. Add a second finger while aiming. Pan and pinch together, then lift in
   either order. Verify no extra point and no displaced panel. Repeat with
   Back, switching apps and sliding over a panel or the command bar.
4. Check ordinary one-finger map scrolling outside the precision tools,
   the pencil, target selection and undo. Check the original mouse gestures
   with a hardware mouse.

Instrument controls are separate work. `NavPanel::add_scrub_targets` and
`place_scrub_targets` already use `ui::DialScrubber` for course and helm.
The telegraph uses its own click mask and `set_telegraph`. The speed dial
reads the simulated `motion().speed_tenths`. V0.1a leaves these paths alone.
