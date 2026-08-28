#include "EditButtonBar.hpp"
#include <object_collab.hpp>
#include "EditorUI.hpp"
#include "../../utils/menuItemLocation.hpp"

using namespace object_collab::prelude;
using namespace geode::prelude;

EditButtonBar* ModEditButtonBar::create(CCArray* objects, CCPoint position, const int tab, const bool hasCreateItems, const int columns, const int rows) {
    if (!ModEditorUI::getEarly() || !hasCreateItems || tab == 13) return EditButtonBar::create(objects, std::move(position), tab, hasCreateItems, columns, rows);

    const Register& objectRegister = ObjectAPI::getRegister();
    std::vector<CreateMenuItem*> newObjects = CCArrayExt<CreateMenuItem>(objects).toVector();

    for (const auto& [key, info] : objectRegister) {
        if (static_cast<int>(info.getEditorTab()) == tab && info.getCustomEditorTab().empty()) {
            CreateMenuItem* createMenuItem = ModEditorUI::getEarly()->getCreateBtn(key, static_cast<int>(info.getEditorButtonColor()));

            newObjects.insert(object_collab_utils::menuItemLocation<CreateMenuItem*>(newObjects, key, &info), createMenuItem);
        }
    }

    return EditButtonBar::create(CCArrayExt(newObjects).inner(), std::move(position), tab, hasCreateItems, columns, rows);
}