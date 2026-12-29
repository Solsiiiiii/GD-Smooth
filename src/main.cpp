#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <chrono>
#include <string>

using namespace geode::prelude;

namespace {
    void applyFPSTarget(std::string const& value) {
        int fps = 60;

        try {
            fps = std::stoi(value);
        } catch (...) {
            log::warn("GD Smooth: invalid FPS target '{}', using 60", value);
            fps = 60;
        }

        if (fps != 60 && fps != 120 && fps != 180 && fps != 240) {
            log::warn("GD Smooth: unsupported FPS target {}, using 60", fps);
            fps = 60;
        }

        if (fps > 60) {
            // Do not pass sub-1/60 intervals to the legacy iOS display-link
            // implementation. On a 60Hz device this can become an invalid
            // frame interval. A dedicated iOS timing hook is required first.
            log::warn(
                "GD Smooth: {} FPS is selected but not applied yet; "
                "high-rate iOS timing is still under development.",
                fps
            );
            return;
        }

        if (auto director = CCDirector::sharedDirector()) {
            director->setAnimationInterval(1.0 / 60.0);
            log::info("GD Smooth: using the safe 60 FPS baseline");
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

class $modify(GDSmoothPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* fpsLabel = nullptr;
        std::chrono::steady_clock::time_point sampleStart =
            std::chrono::steady_clock::now();
        unsigned int frameCount = 0;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) {
            return false;
        }

        if (!Mod::get()->getSettingValue<bool>("show-counter")) {
            return true;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto label = CCLabelBMFont::create("FPS: --", "bigFont.fnt");
        if (!label) {
            log::warn("GD Smooth: could not create FPS label");
            return true;
        }

        label->setAnchorPoint({0.f, 1.f});
        label->setPosition({8.f, winSize.height - 8.f});
        label->setScale(0.35f);
        label->setZOrder(9999);
        this->addChild(label);
        m_fields->fpsLabel = label;
        m_fields->sampleStart = std::chrono::steady_clock::now();
        m_fields->frameCount = 0;

        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        auto label = m_fields->fpsLabel;
        if (!label) {
            return;
        }

        ++m_fields->frameCount;
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration<double>(now - m_fields->sampleStart).count();

        if (elapsed >= 0.5) {
            auto measured = static_cast<unsigned int>(
                static_cast<double>(m_fields->frameCount) / elapsed
            );
            label->setString(("FPS: " + std::to_string(measured)).c_str());
            m_fields->frameCount = 0;
            m_fields->sampleStart = now;
        }
    }
};
