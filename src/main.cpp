#include <Geode/Geode.hpp>
#include <algorithm>
#include <cstdint>

using namespace geode::prelude;

namespace {
    constexpr int64_t MIN_FPS = 1;
    constexpr int64_t MAX_FPS = 60;
    constexpr int64_t DEFAULT_FPS = 60;

    void applyFPSTarget(int64_t requestedFPS) {
        auto fps = std::clamp(requestedFPS, MIN_FPS, MAX_FPS);

        if (fps != requestedFPS) {
            log::warn(
                "GD Smooth: FPS target {} is outside the supported range. Clamped to {}.",
                requestedFPS, fps
            );
        }

        if (auto director = CCDirector::sharedDirector()) {
            director->setAnimationInterval(1.0 / static_cast<double>(fps));
            log::info("GD Smooth: requested {} FPS frame interval", fps);
        } else {
            log::warn("GD Smooth: CCDirector is not available yet; FPS setting was not applied");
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
