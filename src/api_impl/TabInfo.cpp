#include <TabInfo.hpp>
#include "BuilderUtils.hpp"

using namespace object_collab;
using namespace geode::prelude;
using namespace alpha::editor_tabs;

struct TabInfo::Impl {
    std::string tabID;
    CreateTabIcon createTabIcon;
    ToggleTab toggleTab;
    ReloadTab reloadTab;
};

BUILDER(TabInfo);
STRING_FIELD(TabInfo, geode::ZStringView, tabID, TabID);
CALLBACK_FIELD(TabInfo, CreateTabIcon, createTabIcon, createTabIcon, CreateTabIcon, CCNode*);
CALLBACK_FIELD(TabInfo, ToggleTab, toggleTab, toggleTab, ToggleTab, void, bool, state, cocos2d::CCNode*, tab);
CALLBACK_FIELD(TabInfo, ReloadTab, reloadTab, reloadTab, ReloadTab, void, int, rows, int, cols, cocos2d::CCNode*, tab);