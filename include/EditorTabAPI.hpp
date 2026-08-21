#pragma once

#include "TabInfo.hpp"

namespace object_collab {
    using EditorTabRegister = std::vector<std::pair<geode::Mod*, TabInfo>>;

    class OBJC_API_DLL EditorTabAPI {
    public:
        static const EditorTabRegister& getRegister();
        static void registerTab(TabInfo info, geode::Mod* mod = geode::Mod::get());
        static bool removeTab(geode::ZStringView tabID, geode::Mod* mod = geode::Mod::get());

        EditorTabAPI() = delete;
    };
}