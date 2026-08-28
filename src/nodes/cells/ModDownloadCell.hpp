#pragma once

#include <Geode/Geode.hpp>
#include "../../utils/DownloadManager.hpp"

class ModDownloadCell : public cocos2d::CCLayer {
public:
    static ModDownloadCell* create(const object_collab_utils::DownloadManager::ModMetadata& mod, const cocos2d::CCSize& size);
private:
    Slider* m_slider;

    bool init(const object_collab_utils::DownloadManager::ModMetadata& mod, const cocos2d::CCSize& size);
public:
    void setProgress(const float progress);
};