#include <Geode/Geode.hpp>
#include <string>
#include <stdexcept>

using namespace geode::prelude;

namespace {
    constexpr int MIN_FPS = 1;
    constexpr int MAX_FPS = 60;
    constexpr int DEFAULT_FPS = 60;

    int parseFPSTarget(std::string const& value) {
        try {
            size_t parsed = 0;
            int fps = std::stoi(value, &parsed);

            // Reject trailing characters instead of silently accepting "60abc".
            if (parsed != value.size() || fps < MIN_FPS || fps > MAX_FPS) {
                throw std::out_of_range("FPS target outside supported range");
            }

            return fps;
        } catch (...) {
            log::warn(
                "GD Smooth: invalid FPS target '{}'. Using {} FPS. "
                "Enter a whole number from {} to {}.",
                value, DEFAULT_FPS, MIN_FPS, MAX_FPS
            );
            return DEFAULT_FPS;
        }
    }

    void applyFPSTarget(std::string const& value) {
        int fps = parseFPSTarget(value);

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

    applyFPSTarget(mod->getSettingValue<std::string>("fps-target"));

    listenForSettingChanges<std::string>("fps-target", +[](std::string value) {
        applyFPSTarget(value);
    });
}
