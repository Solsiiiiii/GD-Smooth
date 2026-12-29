#include <Geode/Geode.hpp>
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

        auto director = CCDirector::sharedDirector();
        if (director) {
            // This requests a different Cocos2d animation interval. iOS may clamp
            // presentation to the device's physical display refresh rate.
            director->setAnimationInterval(1.0 / static_cast<double>(fps));
            log::info("GD Smooth: requested {} FPS animation interval", fps);
        }
    }
}

$on_mod(Loaded) {
    auto mod = Mod::get();
    applyFPSTarget(mod->getSettingValue<std::string>("fps-target"));

    listenForSettingChanges("fps-target", +[](std::string value) {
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

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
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
