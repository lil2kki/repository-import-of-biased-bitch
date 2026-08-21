#include <EditorPopupConfig.hpp>
#include "BuilderUtils.hpp"

using namespace geode::prelude;
using namespace object_collab::editor_popup;

#define IMPL_VALUES() \
    std::string id; \
    std::string title

#define VALUE_IMPL_VALUES(type, ...) \
    IMPL_VALUES(); \
    ValueUpdateCallback<type __VA_ARGS__> onValue = nullptr; \
    CurrentValueCallback<type> currentValue = nullptr;

#define BASE_VALUE_MENU(name) \
    PTR_BUILDER(name); \
    STRING_FIELD(name, ZStringView, id, ID); \
    STRING_FIELD(name, ZStringView, title, Title);

#define VALUE_MENU(name, type, ...) \
    BASE_VALUE_MENU(name); \
    RELEASABLE_CALLBACK_FIELD(name, ValueUpdateCallback<type __VA_ARGS__>, onValue, onValue, OnValue, void, type __VA_ARGS__, value, const Selected&, selected, Popup*, popup); \
    RELEASABLE_CALLBACK_FIELD(name, CurrentValueCallback<type>, currentValue, currentValue, CurrentValue, type, const Selected&, selected, Popup*, popup);

struct InfoPopup::Impl {
    IMPL_VALUES();
    std::string description;
};

BUILDER(InfoPopup);
STRING_FIELD(InfoPopup, ZStringView, id, ID);
STRING_FIELD(InfoPopup, ZStringView, title, Title);
STRING_FIELD(InfoPopup, ZStringView, description, Description);

struct ToggleMenu::Impl {
    VALUE_IMPL_VALUES(bool);
    bool inverse = false;
};

VALUE_MENU(ToggleMenu, bool);
PRIMITIVE_FIELD(ToggleMenu, bool, inverse, Inverse);

struct NumericMenu::Impl {
    VALUE_IMPL_VALUES(float);
    std::string placeholder = "Num";
    NumericMenu::InputType inputType = NumericMenu::InputType::TextBox;
    size_t precision = 2;
    float stepSize = 1;
    std::optional<float> min = std::nullopt;
    std::optional<float> max = std::nullopt;
};

VALUE_MENU(NumericMenu, float);
STRING_FIELD(NumericMenu, ZStringView, placeholder, Placeholder);
PRIMITIVE_FIELD(NumericMenu, NumericMenu::InputType, inputType, InputType);
PRIMITIVE_FIELD(NumericMenu, size_t, precision, Precision);
PRIMITIVE_FIELD(NumericMenu, float, stepSize, StepSize);
FIELD(NumericMenu, std::optional<float>, min, Min);
FIELD(NumericMenu, std::optional<float>, max, Max);

struct InputMenu::Impl {
    VALUE_IMPL_VALUES(std::string, const&);
    std::string placeholder = "Text";
    std::string allowedChars;
    size_t maxSize = std::string::npos;
};

VALUE_MENU(InputMenu, std::string, const&);
STRING_FIELD(InputMenu, ZStringView, placeholder, Placeholder);
STRING_FIELD(InputMenu, ZStringView, allowedChars, AllowedChars);
PRIMITIVE_FIELD(InputMenu, size_t, maxSize, MaxSize);

struct EnumMenu::Impl {
    VALUE_IMPL_VALUES(std::string, const&);
    EnumValues values = std::vector<std::string>();
};

VALUE_MENU(EnumMenu, std::string, const&);

EnumMenu::Builder&& EnumMenu::Builder::value(std::string value) && {
    if (std::holds_alternative<std::vector<EnumMenu::AliasedValue>>(m_impl->values)) {
        m_impl->values = std::vector<std::string>();
    }

    std::get<std::vector<std::string>>(m_impl->values).emplace_back(std::move(value));

    return std::move(*this);
}

EnumMenu::Builder&& EnumMenu::Builder::values(EnumValues values) && {
    m_impl->values = std::move(values);

    return std::move(*this);
}

bool EnumMenu::hasValues() const {
    return std::visit<bool>(makeVisitor{
        [](const EnumList& list) {
            return list.size();
        },
        [](const EnumAliasList& list) {
            return list.size();
        }
    }, m_impl->values);
}

const EnumMenu::EnumValues& EnumMenu::getValues() const {
    return m_impl->values;
}

EnumMenu::EnumValues EnumMenu::releaseValues() {
    EnumValues values = std::move(m_impl->values);

    m_impl->values = std::vector<std::string>();

    return std::move(values);
}

struct CustomValueMenu::Impl {
    IMPL_VALUES();
    CustomMenuFactory factory;
};

BASE_VALUE_MENU(CustomValueMenu);
RELEASABLE_CALLBACK_FIELD(CustomValueMenu, CustomValueMenu::CustomMenuFactory, factory, factory, Factory, CCMenu*, const Selected&, selected, Popup*, popup);

struct AxisLayoutMenu::Impl {
    IMPL_VALUES();
    std::vector<std::unique_ptr<ValueMenu>> menus;
    Axis axis = Axis::Column;
    float gap = 10;
    float minScale = 0.5f;
    float maxScale = 2;
    AxisDirection mainAxisDirection = AxisDirection::LeftToRight;
    MainAxisAlignment mainAxisAlignment = MainAxisAlignment::Start;
    AxisScaling mainAxisScaling = AxisScaling::Fit;
    AxisDirection crossAxisDirection = AxisDirection::LeftToRight;
    CrossAxisAlignment crossAxisAlignment = CrossAxisAlignment::Center;
    AxisScaling crossAxisScaling = AxisScaling::Fit;
    bool ignoreInvisibleChildren = true;
    Padding padding;
};

BASE_VALUE_MENU(AxisLayoutMenu);
VECTOR_FIELD(AxisLayoutMenu, std::unique_ptr<ValueMenu>, menu, Menus);
PRIMITIVE_FIELD(AxisLayoutMenu, Axis, axis, Axis);
PRIMITIVE_FIELD(AxisLayoutMenu, float, gap, Gap);
PRIMITIVE_FIELD(AxisLayoutMenu, float, minScale, MinScale);
PRIMITIVE_FIELD(AxisLayoutMenu, float, maxScale, MaxScale);
PRIMITIVE_FIELD(AxisLayoutMenu, AxisDirection, mainAxisDirection, MainAxisDirection);
PRIMITIVE_FIELD(AxisLayoutMenu, MainAxisAlignment, mainAxisAlignment, MainAxisAlignment);
PRIMITIVE_FIELD(AxisLayoutMenu, AxisScaling, mainAxisScaling, MainAxisScaling);
PRIMITIVE_FIELD(AxisLayoutMenu, AxisDirection, crossAxisDirection, CrossAxisDirection);
PRIMITIVE_FIELD(AxisLayoutMenu, CrossAxisAlignment, crossAxisAlignment, CrossAxisAlignment);
PRIMITIVE_FIELD(AxisLayoutMenu, AxisScaling, crossAxisScaling, CrossAxisScaling);
PRIMITIVE_FIELD(AxisLayoutMenu, bool, ignoreInvisibleChildren, IgnoreInvisibleChildren);
FIELD(AxisLayoutMenu, Padding, padding, Padding);

struct PopupConfig::Impl {
    IMPL_VALUES();
    float width = 300;
    float height = 200;
    float gapX = 10;
    float gapY = 10;
    float minScale = 0.5f;
    float maxScale = 2;
    InfoPopup info = InfoPopup::builder().build();
    std::vector<std::unique_ptr<ValueMenu>> menus;
    bool triggerToggles = false;
    bool noMultiActivateToggle = false;
    std::vector<std::unique_ptr<ToggleMenu>> leftToggles;
    std::vector<std::unique_ptr<ToggleMenu>> rightToggles;
    OnCloseCallback onClose = nullptr;
};

BUILDER(PopupConfig);
STRING_FIELD(PopupConfig, ZStringView, id, ID);
STRING_FIELD(PopupConfig, ZStringView, title, Title);
PRIMITIVE_FIELD(PopupConfig, float, width, Width);
PRIMITIVE_FIELD(PopupConfig, float, height, Height);

PopupConfig::Builder&& PopupConfig::Builder::gap(float gap) && {
    m_impl->gapX = gap;
    m_impl->gapY = gap;

    return std::forward<PopupConfig::Builder>(*this);
}

PRIMITIVE_FIELD(PopupConfig, float, gapX, GapX);
PRIMITIVE_FIELD(PopupConfig, float, gapY, GapY);
PRIMITIVE_FIELD(PopupConfig, float, minScale, MinScale);
PRIMITIVE_FIELD(PopupConfig, float, maxScale, MaxScale);
FIELD(PopupConfig, InfoPopup, info, Info);
VECTOR_FIELD(PopupConfig, std::unique_ptr<ValueMenu>, menu, Menus);
PRIMITIVE_FIELD(PopupConfig, bool, triggerToggles, TriggerToggles);
PRIMITIVE_FIELD(PopupConfig, bool, noMultiActivateToggle, NoMultiActivateToggle);
VECTOR_FIELD(PopupConfig, std::unique_ptr<ToggleMenu>, leftToggle, LeftToggles);
VECTOR_FIELD(PopupConfig, std::unique_ptr<ToggleMenu>, rightToggle, RightToggles);
RELEASABLE_CALLBACK_FIELD(PopupConfig, OnCloseCallback, onClose, onClose, OnClose, void, CCObject*, sender, const Selected&, selected, Popup*, popup);