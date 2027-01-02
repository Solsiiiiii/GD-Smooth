# GD Smooth

A Geode mod for Geometry Dash 2.2091 on iOS.

## Release 1.0.0

- Editable FPS target setting. Enter a whole number from **1 to 60**.
- Changes are applied immediately through Cocos2d's animation interval.
- No separate on-screen counter is drawn. Use Eclipse Menu's label variables instead:
  - `{fps}` for Eclipse's average FPS value.
  - `{realFps}` for its last-frame timing-based FPS value.
- The displayed result is the measured game rate, not a promise that every requested value will be achieved. iOS and the device display determine the actual cadence.

### Why the limit is 60

The initial supported device is an iPad Air 2 with a 60 Hz display. A 60 Hz screen cannot show more than 60 distinct refreshes per second. Higher values would be misleading on this target, so the setting rejects values above 60 rather than pretending to unlock 120/240 Hz.

## Target setup

- iOS / arm64
- Geometry Dash 2.2091
- Geode SDK 6.2.0
- Initial test device: iPad Air 2 on iOS 15.8.8

## Build

Push to `main` or run **Build GD Smooth (iOS)** manually in the Actions tab. Download the `GD-Smooth-iOS` artifact from the completed workflow.

## Testing checklist

1. Install with the target set to 60.
2. Start a level and confirm the game remains responsive.
3. Add an Eclipse custom label containing `{fps}` and `{realFps}`.
4. Change the GD Smooth target to 30 while the game is running.
5. Confirm Eclipse's values settle near the new cadence and that level timing/gameplay remain stable.
6. Repeat with a few values such as 45 and 59.

This release applies a requested Cocos animation interval. Real device testing is still required to verify the exact cadence on each iOS/GD combination.
