# Navigation Panel V1 (UX-010)

This Android Extended overlay adds a left tab, five station actions and a
naval clock. The buttons appear in this order: CONN, PERISCOPE, CHART, ORDERS
and CREW LOG. Tap an action or tap outside to close the panel. Outside taps
are consumed through release. CREW LOG remains visible and disabled when
its existing feature option is off.

## Implementation and limits

- The panel uses a separate transparent indexed layer with the command bar's
  message font and original drawing primitives for the plates and clock.
  It is composited over the current screen in SDL's letterboxed logical
  coordinates, before the floating ORDERS panel. The window safe area
  bounds the navigation geometry in both centred and wide layouts. The
  station image, side fill and command bar retain their own layout.
- The buttons start at 64 logical pixels high and can grow based on SDL's
  display scale. The layout fits all five above row 459. The available
  vertical safe area can limit the achievable physical target size. A
  Galaxy S23 is needed to validate finger comfort and system Back gestures.
- The clock is 104 logical pixels across on both axes. It uses mission
  hours, minutes and seconds each frame. SDL uses equal scaling on both
  axes. The panel uses a separate red palette when rigged for red.
- Input is filtered before the floating widget, emulated mouse and station
  handlers. The panel claims the emulated press, validates the real finger
  release and cancels on drag, additional fingers, focus loss or context
  changes. Normal CHART can still receive the raw fingers of a pinch
  started on the closed tab. Plot Course, Chart Tools, the zoom box and
  chart captures suppress navigation entirely. Existing exit controls
  remain available.
- CONN, PERISCOPE and CHART use the original hotkey handlers. ORDERS
  uses the existing command panel callback and adds a 1MC footer that
  invokes the existing M route. CREW LOG opens the existing viewer.
- There are no new settings or save fields. Desktop, Classic, and the
  original artwork and station layouts keep their existing paths.

## Galaxy S23 test checklist

The status applies to an actual Galaxy S23 in landscape. Automated checks
run separately. **NOT TESTED** means no device result has been recorded.

| Area | Verify on the device | Result |
| --- | --- | --- |
| CONN | Discreet tab. Open, close, and reach all five buttons comfortably. | NOT TESTED |
| CONN | The telegraph responds as before. Red lighting repaints the overlay. Bottom bar and digital clock still work. | NOT TESTED |
| PERISCOPE | Navigation respects raising and depth restrictions. Rotation and view gestures work. An outside tap closes without turning the view. | NOT TESTED |
| CHART | Navigation, crosshair, relative cursor and virtual CLICK work. | NOT TESTED |
| CHART | Plot Course and Chart Tools suppress the tab without blocking the existing exit controls. Route drawing and tool selection work. | NOT TESTED |
| CHART | Pinch zoom and pan work, including near the tab. The tab returns after leaving the tools. | NOT TESTED |
| ORDERS | The same panel opens once. Depth, tube information and torpedo controls are intact. The original bottom-bar button still works. | NOT TESTED |
| ORDERS | 1MC opens from the footer. Both panels close correctly. | NOT TESTED |
| CREW LOG | History, timestamps, scrolling and closing work. Disabling the feature disables its navigation button. | NOT TESTED |
| Clock | Compare against the digital clock and check hand motion with time compression. Round face and legible hands in both lighting modes. | NOT TESTED |
| General | Outside touches close without an underlying instrument, waypoint or weapon action. Drags, multitouch and cancelled gestures never select a button twice. | NOT TESTED |
| General | No flickering or stale pixels. Test wide and centred stations, modal opening, station switching and returning from the background. | NOT TESTED |
| General | Save a mission or career, reload it and verify state. Preserve a verified copy of existing saves before changing signing certificates. | NOT TESTED |
