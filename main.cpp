#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(InstantComplete, PlayLayer) {
    struct Fields {
        bool buttonAdded = false;
    };

    void onEnter() {
        PlayLayer::onEnter();

        if (m_fields->buttonAdded)
            return;

        auto label = CCLabelBMFont::create(
            "INSTANT COMPLETE",
            "bigFont.fnt"
        );

        if (!label)
            return;

        label->setScale(0.35f);

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(InstantComplete::onComplete)
        );

        if (!button)
            return;

        button->setID("instant-complete-button");

        auto menu = CCMenu::create();

        if (!menu)
            return;

        menu->addChild(button);
        menu->setPosition(CCPointZero);

        auto size = CCDirector::sharedDirector()->getWinSize();

        button->setPosition(
            size.width - 100.f,
            size.height - 55.f
        );

        this->addChild(menu, 9999);

        m_fields->buttonAdded = true;

        log::info("Instant Complete loaded!");
    }

    void onComplete(CCObject*) {
        log::info("Instant Complete activated!");
        this->levelComplete();
    }
};
