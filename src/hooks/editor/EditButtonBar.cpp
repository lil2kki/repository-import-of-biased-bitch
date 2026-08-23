#include "EditButtonBar.hpp"

using namespace object_collab::prelude;
using namespace geode::prelude;

EditButtonBar* ModEditButtonBar::create(CCArray* objects, CCPoint position, const int tab, const bool hasCreateItems, const int columns, const int rows) {
    if (!ModEditorUI::getEarly() || !hasCreateItems || tab == 13) return EditButtonBar::create(objects, std::move(position), tab, hasCreateItems, columns, rows);

    const Register& objectRegister = ObjectAPI::getRegister();
    std::vector<CreateMenuItem*> newObjects = CCArrayExt<CreateMenuItem>(objects).toVector();

    for (const auto& [key, info] : objectRegister) {
        if (static_cast<int>(info.getEditorTab()) == tab && info.getCustomEditorTab().empty()) {
            const ZStringView after = info.getAfterEditorTabMenuItem();
            CreateMenuItem* createMenuItem = ModEditorUI::getEarly()->getCreateBtn(key, static_cast<int>(info.getEditorButtonColor()));

            if (after.empty()) {
                newObjects.insert(newObjects.begin(), createMenuItem);
            } else {
                const auto where = std::find_if(newObjects.begin(), newObjects.end(), [after](CreateMenuItem* item) {
                    #ifdef GEODE_IS_ANDROID
                        return std::string(item->m_spriteFileName) == after;
                    #else
                        return item->m_spriteFileName == after;
                    #endif
                });

                newObjects.insert(where == newObjects.end() ? newObjects.begin() : where + 1, createMenuItem);
            }
        }
    }

    return EditButtonBar::create(CCArrayExt(newObjects).inner(), std::move(position), tab, hasCreateItems, columns, rows);
}