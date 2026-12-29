# GD Smooth

An experimental iOS Geode mod for Geometry Dash 2.2091.

## Target setup

- iOS / arm64
- Geometry Dash 2.2091
- Geode SDK v6.2.0
- Intended first test device: iPad Air 2 on iOS 15.8.8

## Current prototype

- Fixed FPS target selector: 60 / 120 / 180 / 240
- In-game PlayLayer update-rate counter
- iOS GitHub Actions build

**Safety note:** only the 60 FPS baseline is applied in this prototype. Higher values are visible in the selector but intentionally not applied yet. The legacy iOS display-link timing path needs a dedicated, device-safe hook before experimenting with sub-1/60 intervals.

The counter measures PlayLayer update calls, not GPU-presented frames. An iPad Air 2 has a 60Hz display, so this counter cannot show 120 unique visible frames per second.

## Build

Push to `main` or run **Build GD Smooth (iOS)** manually in the Actions tab. Download the `GD-Smooth-iOS` artifact from the completed workflow.

This is an early prototype, not a working high-FPS bypass yet.
