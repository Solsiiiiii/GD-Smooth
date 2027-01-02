# GD Smooth

Custom iOS frame-rate cap for Geometry Dash 2.2091.

## Features

- Enter a custom whole-number FPS target from 1 to 60.
- Changes apply immediately.
- Uses the game's Cocos animation interval.
- Compatible with Eclipse Menu FPS labels: use `{fps}` or `{realFps}` in an Eclipse custom label.
- Does not draw a competing FPS counter.

The actual rate depends on iOS scheduling and the device display. The initial target device, iPad Air 2, has a 60 Hz display, so this release intentionally does not offer targets above 60.

Test at the default 60 FPS first. If the game becomes unstable, disable the mod through Geode safe mode.
