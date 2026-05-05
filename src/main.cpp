#include <Geode/Geode.hpp>
#include <Geode/modify/GJGarageLayer.hpp>

using namespace geode::prelude;

namespace {
    constexpr int kPageNumberTag = 0x50414745;

    bool modEnabled() {
        return Mod::get()->getSettingValue<bool>("mod-enabled");
    }

    void clearPageNumbers(CCMenu* dotMenu) {
        if (!dotMenu) {
            return;
        }

        for (auto node : dotMenu->getChildrenExt()) {
            node->removeChildByTag(kPageNumberTag);
        }
    }

    void addPageNumbers(CCMenu* dotMenu) {
        if (!dotMenu) {
            return;
        }

        clearPageNumbers(dotMenu);

        const auto pageCount = static_cast<int>(dotMenu->getChildrenCount());
        if (pageCount <= 0) {
            return;
        }

        const float labelScale = pageCount >= 10 ? 0.27f : 0.35f;

        for (int index = 0; index < pageCount; ++index) {
            auto dot = dotMenu->getChildByIndex(index);
            if (!dot) {
                continue;
            }

            auto pageText = std::to_string(index + 1);
            auto label = CCLabelBMFont::create(pageText.c_str(), "bigFont.fnt");
            if (!label) {
                continue;
            }

            label->setTag(kPageNumberTag);
            label->setScale(labelScale);
            label->setAnchorPoint({ 0.5f, 0.5f });
            label->setPosition({
                dot->getContentSize().width * 0.5f,
                dot->getContentSize().height * 0.5f
            });
            label->setZOrder(100);
            dot->addChild(label);
        }
    }
}

class $modify(NumericGarageLayer, GJGarageLayer) {
    void refreshPageDots() {
        if (!m_navDotMenu) {
            return;
        }

        if (!modEnabled()) {
            clearPageNumbers(m_navDotMenu);
            return;
        }

        addPageNumbers(m_navDotMenu);
    }

    bool init() {
        if (!GJGarageLayer::init()) {
            return false;
        }

        this->refreshPageDots();
        return true;
    }

    void setupPage(int page, IconType type) {
        GJGarageLayer::setupPage(page, type);
        this->refreshPageDots();
    }

    void selectTab(IconType type) {
        GJGarageLayer::selectTab(type);
        this->refreshPageDots();
    }
};
