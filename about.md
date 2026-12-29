# GD Smooth

Experimental iOS frame-interval controls and an in-game update-rate counter for Geometry Dash.

## Important limitations

The FPS counter measures calls to the PlayLayer update function. It is not a GPU presentation or display-refresh measurement.

The fixed FPS setting changes Cocos2d's requested animation interval. iOS and the device display may clamp actual presentation to supported refresh rates. On an iPad Air 2, the physical display is 60Hz, so selecting 120/180/240 does not create additional visible refreshes.

This is an experimental development build. Test with the default 60 setting first and keep Geode's safe mode available if the game becomes unstable.
