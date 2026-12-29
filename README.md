# GD Smooth

An experimental iOS Geode mod for Geometry Dash 2.2091.

## Target setup

- iOS / arm64
- Geometry Dash 2.2091
- Geode SDK v6.2.0
- Intended first test device: iPad Air 2 on iOS 15.8.8

## Current prototype

- Fixed internal animation interval setting: 60 / 120 / 180 / 240
- In-game PlayLayer update-rate counter
- iOS GitHub Actions build

**Important:** The counter measures PlayLayer update calls, not GPU-presented frames. iOS may clamp the requested animation interval to the hardware display refresh rate. An iPad Air 2 has a 60Hz display; higher settings are experimental and do not make it a 120Hz screen.

## Build

Push to `main` or run **Build GD Smooth (iOS)** manually in the Actions tab. Download the `GD-Smooth-iOS` artifact from the completed workflow.

This is an experimental prototype, not a verified FPS unlocker yet.
