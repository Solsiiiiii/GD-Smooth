#include <Geode/Geode.hpp>
#include <algorithm>
#include <cstdint>

using namespace geode::prelude;

namespace {
    constexpr int64_t MIN_TARGET_FPS = 1;
    constexpr int64_t MAX_TARGET_FPS = 240;

    // The legacy iOS Cocos2d display-link implementation used by this
    // Geometry Dash/Geode target runs at the device refresh rate or an
    // integer divisor of it. The iPad Air 2 display is 60 Hz.
    constexpr int64_t MAX_DEVICE_FPS = 60;

    void applyFPSTarget(int64_t requestedFPS) {
        const auto target = std::clamp(requestedFPS, MIN_TARGET_FPS, MAX_TARGET_FPS);
        const auto effectiveFPS = std::min(target, MAX_DEVICE_FPS);

        auto director = CCDirector::sharedDirector();
        if (!director) {
            log::warn("GD Smooth: CCDirector is not available; will retry when the setting changes");
            return;
        }

        // setAnimationInterval() on the iOS backend converts this interval
        // to a CADisplayLink frame interval. Never pass a target above the
        // display refresh rate: that would truncate the interval to zero.
        director->setAnimationInterval(1.0 / static_cast<double>(effectiveFPS));

        if (target > effectiveFPS) {
            log::info(
                "GD Smooth: target {} FPS exceeds this device's 60 Hz display; using {} FPS",
                target, effectiveFPS
            );
        } else {
            log::info("GD Smooth: applied {} FPS target", effectiveFPS);
        }
    }
}

$on_mod(Loaded) {
    auto mod = Mod::get();

    applyFPSTarget(mod->getSettingValue<int64_t>("fps-target"));

    listenForSettingChanges<int64_t>("fps-target", +[](int64_t value) {
        applyFPSTarget(value);
    });
}
