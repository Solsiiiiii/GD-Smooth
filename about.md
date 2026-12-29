# GD Smooth

Experimental iOS frame pacing controls and an in-game update-rate counter for Geometry Dash.

## Current prototype

- Fixed target selector for 60 / 120 / 180 / 240.
- Only the safe 60 FPS baseline is applied.
- Higher targets are intentionally not applied yet. A dedicated iOS timing hook must be implemented and tested before using intervals shorter than 1/60 second.
- The on-screen counter measures PlayLayer update calls, not GPU-presented frames.

The iPad Air 2 has a 60Hz display. This mod does not change the display refresh rate, and higher selected targets do not yet unlock higher rendering rates.

This is an experimental development build. Test with the default 60 setting first and keep Geode safe mode available if the game becomes unstable.
