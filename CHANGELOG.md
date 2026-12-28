# Changelog

## Mobile [1.0.0]

First stable Silent Heritage Mobile release for Android Extended.

- Added a relative precision cursor and an invisible CLICK zone for plotting,
  with two-finger pan and zoom. Chart Tools use the relative cursor and CLICK.
  A fresh press on the title bar starts dragging and release or interruption
  ends it. The CONN shortcut and PLOT COURSE exit still accept direct taps
  (UX-001 to UX-004, UX-013).
- Drag horizontally on the engine telegraph to preview and select one of its
  original orders, then release to confirm. The speedometer shows actual speed.
  The preview arrow also works in the red-lit GAUGES panel (UX-005).
- Inset the clock and buttons on the original bottom bar. Larger touch
  targets retain the button or time-compression segment selected at touch-down.
  In Chart, short taps just above a button activate it, and drags and pinches
  pass to the map (UX-012, UX-014).
- Fixed initial contact acquisition in generated night encounters. Placement
  uses the calculated mission lighting. Detection formulas and the contact
  loss timer are unchanged (SIM-008).
- Added persistent signing and a shared Android version-code sequence for
  approved experimental, candidate and stable APKs. An in-place update
  to `1.0.0-dev.45` preserved saves on the Galaxy S23 (AND-004).

The Android 7.0+ Extended APK contains the engine, SDL and the project
launcher icon. Supply a legally obtained copy of Silent Hunter 1.31
(Commander's Edition). On first launch select the installed game folder
containing `SH.EXE` and `DATA`, the Commander's Edition CD files, or the
folder containing its ISO. Original game files are supplied separately.

To update in place, keep application ID `com.conningtower.silentheritage.extended`
and install an APK with the same signing certificate and a higher version code.

## Mobile [0.9.0]

Android Extended baseline. This version covers the
Android Extended touch changes integrated in PR #2 and validated on the Galaxy S23.

- Added a relative precision cursor and an invisible CLICK zone for drawing and
  placing chart elements. The zone grew by 50% from the previous prototype.
- Added direct taps for chart tools and exit controls. Two-finger pan and zoom
  remain available when both touches start outside CLICK.
- Added horizontal drag on the original engine telegraph to preview discrete
  orders and confirm on release. The speedometer shows actual speed.
- Fixed the telegraph preview arrow in the red-lit GAUGES panel.

The APK uses application ID `com.conningtower.silentheritage.extended`. It
requires the player's own Silent Hunter installation files. For installation
over an older APK, Android requires the same signing certificate and an
eligible version code. See [the migration notes](https://github.com/pblangar/SilentHeritage/blob/main/RELEASING.md#android-signing-and-migration).

## [0.3.0] - 2026-10-27

### Added

- Extended career: a REQUESTS menu on the BASE MENU. TORPEDO LOAD places the
  next patrol's torpedoes in the tubes and racks, among the types in service,
  new types being short for their first three months; DECK GUN moves a fleet
  boat's gun fore or aft, or fits a second gun for a commander in good
  standing; PATROL AREA lets a commander in good standing choose the next
  patrol's zone among those the command may assign; BOAT TRANSFER asks for
  a newer class, granted or not once per port visit, by the commander's
  awards, rank and patrols in the boat; REFIT fits a refit item (radar,
  PPI, bathythermograph...) up to three months before its usual delivery,
  never before its date.
- Extended fathometer soundings: the depth under keel gauge shows only the
  soundings taken with its SOUND knob, and nearby escorts may hear their
  ping (not while deafened by depth charges).
- Extended REALISTIC DEPTHS realism option, in place of LIMITED DEPTH DATA:
  the periscope, radar and bridge depths of the Historical Realism Patch,
  the decks awash proportionally shallower.
- The game can be installed from the Commander's Edition CD: the asset
  setup (or `--data`) accepts the CD, a copy of its files, or the folder
  holding its `.iso` image, and unpacks the game into the Silent Heritage
  folder (into the app on Android).

### Changed

- A version of Silent Hunter other than 1.31 (the Commander's Edition's) is
  refused with a message saying so, instead of an obscure table error.
- Android: Enter on the on-screen keyboard only hides it; the text being
  typed (such as a new captain's name) is not validated.

### Fixed

- Android: the back gesture from the right edge no longer opens the TDC
  from the control room, nor does a tap beside the picture.
- Extended: a career saved at sea in fog by the original game resumes in
  its fog.

## [0.2.0] - 2026-10-16

### Added

- Extended scenario editor: the wide screen. The chart's map fills the
  window's width, the menu bar runs across it and the dialogs are centred;
  the editor follows the WIDE SCREEN option.
- Extended chart tools: marks show the mission time they were put; circles
  and measures can also be clicked or tapped at both ends; new toolbox
  icons.
- Extended SJ radar: the held beam's bearing is set by a drag or the mouse
  wheel, like the other dials.
- Extended deck gun: the sea is grabbed anywhere level with the sight,
  beside it on a wide window too.
- Extended chart: at the edge of the screen the pointer stays put and the
  chart scrolls on at a steady pace.
- Extended SINGLE MISSION menu: Tab goes through the buttons row by row.
- Desktop: the command bar options are ORIGINAL BAR and EXTENDED BAR, the
  layouts with an ORDERS button being for touch screens.

### Fixed

- The mouse pointer no longer disappears for good after a GAME OVER.
- A manned deck gun fires by itself again.
- Touch screens: the first tap on the chart after a tap on a panel is no
  longer lost (the eraser only framed the drawing), and the eraser frames
  nothing under a finger.
- Extended chart: Enter no longer ends the plotting or asks to clear the
  chart.
- Extended bridge: the deck slides out of the wide view as in the original,
  and the whole width of a wide bridge turns the view.
- Extended torpedo page: a Mark 27 on an empty slot has no dark outline
  around it.

## [0.1.1] - 2026-10-13

### Added

- macOS packages: a disk image per version, with one app for Apple Silicon
  and Intel Macs, macOS 13.3 or later. Not notarized: the first start needs
  "Open Anyway" in System Settings.
- Extended: the Esc menu has Game Options and Save; WIDE SCREEN can be
  changed during a mission.
- Extended chart tools: two-line tips worded for the mouse or a finger, and
  a line's next point dragged from its end.
- Android: Back in a mission goes back to the conn, where it opens the END
  MISSION menu.

### Fixed

- Extended: the videos have black bars beside them instead of the brass.
- The window keeps the screen's shape, and the mouse pointer moves over the
  frame beside the screens; in fullscreen it stays off the black bars.
- With the wide screen off, fullscreen shows the 4:3 picture between black
  bars.
- The chart scrolls only at the very edges of the screen.
- Extended chart: the tool's cross shows only over the map, the zoom hint
  no longer covers the command bar, and the clock box shows when it opens.
- The SH icon's letters are centred, on every system: the icons built on
  newer Linux distributions (the Android and Windows ones) drew them off
  centre.
- The ARM builds (Linux aarch64, Android on ARM) compute the sun's position,
  and so the daylight colours, exactly as the others.

## [0.1.0] - 2026-10-12

The first release: the whole game, in the classic version
([CLASSIC.md](CLASSIC.md)) and the extended one ([EXTENDED.md](EXTENDED.md)).

### Added

- Release packages for Android (arm64-v8a and x86_64), Linux (tarball and
  AppImage, x86_64 and aarch64) and Windows (zip, x64), for both versions.
- Android: the saves are kept by Android's backup.
- Windows: the program's icon and version information; no console window.
