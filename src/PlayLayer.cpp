#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CheckpointObject.hpp>
// #include <Geode/modify/GameObject.hpp>
#include <Geode/utils/general.hpp>
#include <Geode/utils/random.hpp>
#include <time.h>
#include "Utils.hpp"

using namespace geode::prelude;
// #include <geode.custom-keybinds/include/Keybinds.hpp>
// uint64_t g_forwards = 0;

class $modify(SMCheckpointObject, CheckpointObject) {
    struct Fields {
        uint64_t m_seed;
        uint64_t m_seed2;
        uint64_t m_seed3;
    };
};

class $modify(SMPlayLayer, PlayLayer) {	
    struct Fields {
        CCLabelBMFont* m_seedLabel;
        uint64_t m_startSeed;
        uint64_t m_startSeed2;
        uint64_t m_startSeed3;
        // uint64_t m_startF3;
        uint64_t m_startSeedCheckpoint;
        uint64_t m_startSeed2Checkpoint;
        uint64_t m_startSeed3Checkpoint;
        // uint64_t m_startF3Checkpoint;
        bool m_hasCheckpoint;
    };

	bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        if (m_uiLayer) {
            auto mod = Mod::get();
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            auto label = CCLabelBMFont::create("seed", "chatFont.fnt");
            label->setPosition(ccp(winSize.width - 15, 15));
            label->setScale(mod->getSettingValue<float>("label-scale"));
            label->setOpacity(mod->getSettingValue<char>("label-opacity"));
            label->setAnchorPoint({1,0});
            label->setID("seed-label"_spr);
            m_uiLayer->addChild(label);
            m_fields->m_seedLabel = label;
        }
        m_fields->m_hasCheckpoint = false;
        return true;
    }
    // TODO: fix bug where the seed still overwrites when restarting before attempt 1 load
    void loadDefaultColors() {
        PlayLayer::loadDefaultColors();
        auto mod = Mod::get();
        auto seedGeneration = mod->getSettingValue<std::string>("seed-generation");
        if (mod->getSettingValue<bool>("force-seed")) {
            auto res = geode::utils::numFromString<uint64_t>(mod->getSettingValue<std::string>("seed"));
            GameToolbox::fast_srand(res.unwrapOr(0));
        } else if (seedGeneration != "Unchanged") {
            if (seedGeneration == "Vanilla") {
                struct timeval p;
                gettimeofday(&p, 0);
                int32_t seed = (int32_t)(p.tv_usec * (uint64_t)(p.tv_sec));
                GameToolbox::fast_srand((int32_t)seed);
            } else if (seedGeneration == "64-bit") {
                struct timeval p;
                gettimeofday(&p, 0);
                uint64_t seed = p.tv_usec * p.tv_sec;
                GameToolbox::fast_srand(seed);
            } else if (seedGeneration == "Geode") {
                GameToolbox::fast_srand(geode::utils::random::generate<uint64_t>(0, 18446744073709551615));
            }
        }
        if (mod->getSettingValue<bool>("force-secondary-seed")) {
            auto res = geode::utils::numFromString<uint64_t>(mod->getSettingValue<std::string>("secondary-seed"));
            setSecondarySeed(res.unwrapOr(0));
        }
        if (mod->getSettingValue<bool>("force-tertiary-seed")) {
            auto res = geode::utils::numFromString<uint64_t>(mod->getSettingValue<std::string>("tertiary-seed"));
            setTertiarySeed(res.unwrapOr(0));
        }
        if (!getLastCheckpoint()) {
            m_fields->m_startSeed = GameToolbox::getfast_srand();
            m_fields->m_startSeed2 = getSecondarySeed();
            m_fields->m_startSeed3 = getTertiarySeed();
            m_fields->m_hasCheckpoint = false;
        } else {
            m_fields->m_hasCheckpoint = true;
        }
    }
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!m_fields->m_seedLabel) return;
        auto mod = Mod::get();
        std::string str = "";
        bool extraNewline = false;
        if (getSettingFast<"show-seed", bool>()) {
            str += fmt::format("Seed: {}\n", GameToolbox::getfast_srand());
            extraNewline = true;
        }
        if (getSettingFast<"show-starting-seed", bool>()) {
            str += fmt::format("Starting Seed: {}\n", m_fields->m_startSeed);
            if (m_fields->m_hasCheckpoint) {
                str += fmt::format("Checkpoint Seed: {}\n", m_fields->m_startSeedCheckpoint);
            }
            extraNewline = true;
        }
        if (getSettingFast<"show-secondary-seed", bool>()) {
            if (extraNewline) str += "\n";
            str += fmt::format("Seed2: {}\n", getSecondarySeed());
            extraNewline = true;
        }
        if (getSettingFast<"show-starting-secondary-seed", bool>()) {
            if (extraNewline && !getSettingFast<"show-secondary-seed", bool>()) str += "\n";
            str += fmt::format("Starting Seed2: {}\n", m_fields->m_startSeed2);
            if (m_fields->m_hasCheckpoint) {
                str += fmt::format("Checkpoint Seed2: {}\n", m_fields->m_startSeed2Checkpoint);
            }
            extraNewline = true;
        }
        if (getSettingFast<"show-tertiary-seed", bool>()) {
            if (extraNewline) str += "\n";
            str += fmt::format("Seed3: {}\n", getTertiarySeed());
        }
        if (getSettingFast<"show-starting-tertiary-seed", bool>()) {
            if (extraNewline && !getSettingFast<"show-tertiary-seed", bool>()) str += "\n";
            str += fmt::format("Starting Seed3: {}\n", m_fields->m_startSeed3);
            if (m_fields->m_hasCheckpoint) {
                str += fmt::format("Checkpoint Seed3: {}\n", m_fields->m_startSeed3Checkpoint);
            }
        }
        m_fields->m_seedLabel->setString(str.c_str());
    }
    CheckpointObject* createCheckpoint() {
        auto checkpoint = PlayLayer::createCheckpoint();
        static_cast<SMCheckpointObject*>(checkpoint)->m_fields->m_seed = GameToolbox::getfast_srand();
        static_cast<SMCheckpointObject*>(checkpoint)->m_fields->m_seed2 = getSecondarySeed();
        static_cast<SMCheckpointObject*>(checkpoint)->m_fields->m_seed3 = getTertiarySeed();
        return checkpoint;
    }
    void loadFromCheckpoint(CheckpointObject* checkpoint) {
        PlayLayer::loadFromCheckpoint(checkpoint);
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("force-seed") && mod->getSettingValue<bool>("consistent-checkpoint-seed")) {
            GameToolbox::fast_srand(static_cast<SMCheckpointObject*>(checkpoint)->m_fields->m_seed);
        }
        if (mod->getSettingValue<bool>("force-secondary-seed") && mod->getSettingValue<bool>("consistent-secondary-seed")) {
            setTertiarySeed(static_cast<SMCheckpointObject*>(checkpoint)->m_fields->m_seed2);
        }
        if (mod->getSettingValue<bool>("force-tertiary-seed") && mod->getSettingValue<bool>("consistent-tertiary-seed")) {
            setTertiarySeed(static_cast<SMCheckpointObject*>(checkpoint)->m_fields->m_seed3);
        }
        m_fields->m_startSeedCheckpoint = GameToolbox::getfast_srand();
        m_fields->m_startSeed2Checkpoint = getSecondarySeed();
        m_fields->m_startSeed3Checkpoint = getTertiarySeed();
    }
};

// class $modify(SMGameObject, GameObject) {
//     void commonSetup() {
//         GameObject::commonSetup();
//         geode::log::info("GameObject::commonSetup() ~ ID {} ~ X {} Y {} ~ Var {} ~", this->m_objectID, this->getPositionX(), this->getPositionY(), this->m_varianceIndex);
//         // g_forwards++;
//     }
//     void resetObject() {
//         GameObject::resetObject();
//         geode::log::info("GameObject::resetObject() ~ ID {} ~ X {} Y {} ~ Var {} ~", this->m_objectID, this->getPositionX(), this->getPositionY(), this->m_varianceIndex);
//         // g_forwards++;
//     }
// };