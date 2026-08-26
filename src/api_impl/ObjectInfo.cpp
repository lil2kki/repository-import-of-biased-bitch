#include <ObjectInfo.hpp>
#include <ObjectAPI.hpp>
#include "BuilderUtils.hpp"
#include "../hooks/editor/EditorUI.hpp"

using namespace object_collab;
using namespace geode::prelude;

struct QuickObject::Impl {
    GameObjectType objectType = GameObjectType::Solid;
    ZLayer defaultZLayer = ZLayer::Default;
    int defaultZOrder = 2;
};

BUILDER(QuickObject);
PRIMITIVE_FIELD(QuickObject, GameObjectType, objectType, ObjectType);
PRIMITIVE_FIELD(QuickObject, ZLayer, defaultZLayer, DefaultZLayer);
PRIMITIVE_FIELD(QuickObject, int, defaultZOrder, DefaultZOrder);

struct ComplexObject::Impl {
    ObjectFactory factory = nullptr;
    CustomProperties customProperties;
};

BUILDER(ComplexObject);
CALLBACK_FIELD(ComplexObject, ObjectFactory, factory, factory, Factory, CustomObjectInterface*, ObjectInfo*, info);

ComplexObject::Builder&& ComplexObject::Builder::customProperties(CustomPropertiesList customProperties) && {
    m_impl->customProperties = std::move(customProperties).releaseMap();

    return std::move(*this);
}

const CustomProperties& ComplexObject::getCustomProperties() const {
    return m_impl->customProperties;
}

struct ObjectInfo::Impl {
    std::string id;
    std::string sprite;
    ObjectConstruction construction = QuickObject::builder().build();
    EditorTab editorTab = EditorTab::Solids;
    std::string customEditorTab;
    ObjectMenuItemIdentifier afterEditorTabMenuItem = "";
    EditorButtonColor editorButtonColor = EditorButtonColor::Aqua;
    ObjectPopupFactory editObject = nullptr;
    ObjectPopupFactory editSpecial = nullptr;
};

BUILDER(ObjectInfo);
STRING_FIELD(ObjectInfo, std::string_view, id, ID);
STRING_FIELD(ObjectInfo, ZStringView, sprite, Sprite);
FIELD(ObjectInfo, ObjectConstruction, construction, Construction);
PRIMITIVE_FIELD(ObjectInfo, EditorTab, editorTab, EditorTab);
STRING_FIELD(ObjectInfo, ZStringView, customEditorTab, CustomEditorTab);
FIELD(ObjectInfo, ObjectMenuItemIdentifier, afterEditorTabMenuItem, AfterEditorTabMenuItem);

bool ObjectInfo::hasAfterEditorTabMenuItem() const {
    return std::visit<bool>(makeVisitor{
        [](std::string_view sprite) {
            return sprite.size();
        },
        [](int objectID) {
            return objectID != 0;
        }
    }, m_impl->afterEditorTabMenuItem);
}

PRIMITIVE_FIELD(ObjectInfo, EditorButtonColor, editorButtonColor, EditorButtonColor);
CALLBACK_FIELD(ObjectInfo, ObjectPopupFactory, editObject, editObject, EditObject, PopupOptions, const Selected&, selected);
CALLBACK_FIELD(ObjectInfo, ObjectPopupFactory, editSpecial, editSpecial, EditSpecial, PopupOptions, const Selected&, selected);

CreateMenuItem* ObjectInfo::setupCreateMenuItem() const {
    EditorUI* editorUI = ModEditorUI::getEarly();

    if (!editorUI) return nullptr;

    if (std::optional<uint32_t> id = ObjectAPI::getCustomObjectNumericID(m_impl->id)) {
        return editorUI->getCreateBtn(*id, static_cast<int>(m_impl->editorButtonColor));
    } else {
        return nullptr;
    }
}