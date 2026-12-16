#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/SetupRandAdvTriggerPopup.hpp>
#include <Geode/modify/RandTriggerGameObject.hpp>
#include <Geode/modify/ButtonSprite.hpp>
#include <Geode/modify/CCMenuItemSpriteExtra.hpp>
#include <Geode/utils/general.hpp>
#include <Geode/ui/Notification.hpp>
// #include <Geode/utils/general.hpp>

using namespace geode::prelude;
// #include <geode.custom-keybinds/include/Keybinds.hpp>

class $modify(SMSetupRandAdvTriggerPopup, SetupRandAdvTriggerPopup) {
    struct Fields {
        RandTriggerGameObject* m_object;
    };
    void onCopy(CCObject* sender) {
        if (!m_fields->m_object) {
            geode::Notification::create("Failed to copy")->show();
            return;
        }

        auto& chanceObjects = m_fields->m_object->m_chanceObjects;
        if (chanceObjects.size() < 1) {
            geode::Notification::create("Nothing to copy")->show();
            return;
        }

        StringBuffer<> str;
        for (size_t i = 0; i < chanceObjects.size(); i++) {
            auto& chance = chanceObjects[i];
            str.append("{}.{}", chance.m_groupID, chance.m_chance);
            if (i < chanceObjects.size() - 1) {
                str.append('.');
            }
        }
        geode::utils::clipboard::write(str.str());
        geode::Notification::create("Copied ChanceObjects to clipboard")->show();
    }
    bool init(RandTriggerGameObject* object, CCArray* objects) {
        if (!SetupRandAdvTriggerPopup::init(object, objects)) return false;
        if (!object) return true;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        m_fields->m_object = object;
        auto spr = ButtonSprite::create("Copy");
        spr->setScale(0.8);
        auto button = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(SMSetupRandAdvTriggerPopup::onCopy)
        );
        m_buttonMenu->addChild(button);
        button->setPosition({130, winSize.height - 90});

        return true;
    }
};