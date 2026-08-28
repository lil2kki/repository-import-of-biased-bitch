#pragma once

#include "utils/PopupExtra.hpp"
#include "../utils/DownloadManager.hpp"

class DownloaderPopup : public PopupExtra {
public:
    static DownloaderPopup* create(std::vector<std::string> modIDs);
private:
    geode::ScrollLayer* m_scrollLayer;
    arc::TaskHandle<> m_downloadTask;

    DownloaderPopup();
    bool init(std::vector<std::string> modIDs);
    void reportMod(const object_collab_utils::DownloadManager::ModMetadata& mod, const float progress);
    void keyBackClicked() override;
};