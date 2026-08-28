#pragma once

#include <object_collab.hpp>

namespace object_collab_utils {
    template<typename T>
    concept IsRef = std::is_same_v<T, geode::Ref<cocos2d::CCNode>>;

    template<typename T>
    concept IsPtr = std::is_same_v<T, CreateMenuItem*>;

    template<typename T> requires (IsRef<T> || IsPtr<T>)
    std::vector<T>::const_iterator menuItemLocation(const std::vector<T>& nodes, const int key, const object_collab::ObjectInfo* info) {
        using namespace geode::prelude;
        using namespace object_collab::prelude;

        if (info->hasAfterEditorTabMenuItem()) {
            const auto where = std::find_if(nodes.begin(), nodes.end(), [&after = info->getAfterEditorTabMenuItem()](T node) {
                CreateMenuItem* menuItem;

                if constexpr (IsRef<T>) {
                    menuItem = reinterpret_cast<CreateMenuItem*>(static_cast<Ref<CCNode>>(node).data());
                } else {
                    menuItem = static_cast<CreateMenuItem*>(node);
                }

                if (std::holds_alternative<std::string>(after)) {
                    #ifdef GEODE_IS_ANDROID
                        return std::string(menuItem->m_spriteFileName) == std::get<std::string>(after);
                    #else
                        return menuItem->m_spriteFileName == std::get<std::string>(after);
                    #endif
                } else {
                    return menuItem->m_objectID == std::get<int>(after);
                }
            });

            return where == nodes.end() ? nodes.begin() : where + 1;
        } else {
            return nodes.begin();
        }
    }
}