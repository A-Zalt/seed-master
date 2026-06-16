#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/UILayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/OverlayManager.hpp>
// #include <Geode/modify/CCScheduler.hpp>
// #include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;
// CCLabelBMFont* g_label;
// int g_forwards = 0;

$on_mod(Loaded) {
    listenForSettingChanges<float>("label-scale", [](float value) {
        auto layer = PlayLayer::get();
        if (!layer || !layer->m_uiLayer) return;
        auto label = layer->m_uiLayer->getChildByID("seed-label"_spr);
        if (!label) return;
        static_cast<CCLabelBMFont*>(label)->setScale(value);
    });
    listenForSettingChanges<int>("label-opacity", [](int value) {
        auto layer = PlayLayer::get();
        if (!layer || !layer->m_uiLayer) return;
        auto label = layer->m_uiLayer->getChildByID("seed-label"_spr);
        if (!label) return;
        static_cast<CCLabelBMFont*>(label)->setOpacity(value);
    });
    listenForSettingChanges<bool>("hide-settings-button", [](bool value) {
        auto layer = CCScene::get()->getChildByType<PauseLayer>(0);
        if (!layer) return;
        auto menu = layer->getChildByID("left-button-menu");
        if (!menu) return;
        auto btn = menu->getChildByID("settings-button"_spr);
        if (!btn) return;
        btn->setVisible(!value);
        menu->updateLayout();
    });
    // g_label = CCLabelBMFont::create("test", "chatFont.fnt");
    // g_label->setScale(0.5);
    // g_label->setPosition({15, 15});
    // g_label->setAnchorPoint({0, 1});
    // geode::OverlayManager::get()->addChild(g_label);
}
// class $modify(SMScheduler, cocos2d::CCScheduler) {
//     void update(float dt) {
//         cocos2d::CCScheduler::update(dt);
//         if (g_label) {
//             g_label->setString(fmt::format("Secondary Seed: {}\nTertiary Seed: {} ({})", 
//             *reinterpret_cast<uint64_t*>(geode::base::get() + 0x6c2ef8), 
//             *reinterpret_cast<uint64_t*>(geode::base::get() + 0x6c2ee0),
//             g_forwards
//             ).c_str());
//         }
//     }
// };
// class $modify(SMGameObject, GameObject) {
//     void commonSetup() {
//         GameObject::commonSetup();
//         g_forwards++;
//     }
//     void resetObject() {
//         GameObject::resetObject();
//         g_forwards++;
//     }
// };