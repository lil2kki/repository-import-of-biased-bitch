#pragma once

#include <object_collab.hpp>
#include "DownloaderPopup.hpp"
#include "utils/NewBorder.hpp"
#include "../utils/makeVector.hpp"
#include <vector>

class CompatPopup : public PopupExtra {
    enum class CurrentModState {
        DisabledMissing,
        Disabled,
        Missing
    };
public:
    static CompatPopup* create(CCLayer* levelContainerLayer, geode::Function<void()> callback);
private:
    const CurrentModState m_state;
    geode::Function<void()> m_callback;
    CCLayer* m_levelContainerLayer;

    CompatPopup(CCLayer* levelContainerLayer, geode::Function<void()> callback);
    bool init() override;
    cocos2d::CCNode* getModLogo(std::string modID, geode::Mod* mod);
    void onFix();
    void closeWithEnabled();
    void onClose(cocos2d::CCObject* object) override;
    CurrentModState getModState(CCLayer* levelContainerLayer);
};