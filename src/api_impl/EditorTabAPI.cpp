#include <EditorTabAPI.hpp>
#include <ObjectAPI.hpp>

using namespace object_collab;
using namespace geode::prelude;

static EditorTabRegister REGISTER;

const EditorTabRegister& EditorTabAPI::getRegister() {
    return REGISTER;
}

void EditorTabAPI::registerTab(TabInfo info, Mod* mod) {
    const ZStringView modID = mod->getID();

    if (!info.getTabID().view().starts_with(modID + "/")) {
        return log::error("[{}] Tab ID must use the \"\"_spr operator!", modID);
    }

    REGISTER.emplace_back(mod, std::move(info));
}

bool EditorTabAPI::removeTab(ZStringView tabID, Mod* mod) {
    const auto entry = std::find_if(REGISTER.begin(), REGISTER.end(), [tabID](const std::pair<Mod*, TabInfo>& tab) {
        return tab.second.getTabID() == tabID;
    });

    if (entry == REGISTER.end()) {
        return false;
    } else {
        REGISTER.erase(entry);

        return true;
    }
}