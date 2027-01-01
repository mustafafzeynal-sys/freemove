#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

class $modify(FreeMoveUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = CCMenu::create();
        auto size = CCDirector::get()->getWinSize();
        menu->setPosition({ size.width - 100.f, size.height / 2 });

        auto add = [&](char const* text, int tag, CCPoint pos) {
            auto sprite = ButtonSprite::create(text);
            sprite->setScale(0.6f);
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(FreeMoveUI::onFreeMove));
            button->setTag(tag);
            button->setPosition(pos);
            menu->addChild(button);
        };

        add("U", 0, { 0.f, 30.f });
        add("D", 1, { 0.f, -30.f });
        add("L", 2, { -30.f, 0.f });
        add("R", 3, { 30.f, 0.f });
        add("#", 4, { 0.f, 0.f }); // step ayari

        this->addChild(menu, 100);
        return true;
    }

    void onFreeMove(CCObject* sender) {
        int tag = sender->getTag();
        if (tag == 4) {
            openSettingsPopup(Mod::get());
            return;
        }

        // 1 blok = 30 birim
        float step = static_cast<float>(
            Mod::get()->getSettingValue<double>("step")) * 30.f;

        CCPoint offset;
        if (tag == 0) offset = ccp(0.f, step);
        if (tag == 1) offset = ccp(0.f, -step);
        if (tag == 2) offset = ccp(-step, 0.f);
        if (tag == 3) offset = ccp(step, 0.f);

        auto objects = this->getSelectedObjects();
        if (!objects) return;
        for (int i = 0; i < objects->count(); i++) {
            auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
            this->moveObject(object, offset);
        }
    }
};
