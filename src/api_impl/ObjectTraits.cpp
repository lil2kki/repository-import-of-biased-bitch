#include <ObjectTraits.hpp>
#include "BuilderUtils.hpp"

using namespace object_collab;
using namespace geode::prelude;

struct ObjectTraits::Impl {
    GameObjectType gameObjectType = GameObjectType::Solid;
    int defaultMainColorID = 1004;
    ZLayer defaultZLayer = ZLayer::Default;
    int defaultZOrder = 2;
    short speedMod = 0;
    bool canRotateFree = false;
    bool ignoreEditorDuration = false;
    bool isColorTrigger = false;
    bool isSpawnableTrigger = true;
    bool isStoppableTrigger = true;
    bool isEditorSpawnableTrigger = true;
    bool isSpeedObject = false;
    bool isEditorReserved = false;
    bool omitTrashTexture = false;
    bool shouldLockX = false;
    bool shouldNotHideAnimFreeze = false;
    bool usesFreezeAnimation = false;
    bool usesSpecialAnimation = false;
    OnPlayShineEffect onPlayShineEffect = nullptr;
    OnActionCommand onControlIDCommand = nullptr;
    OnActionCommand onObjectGroupCommand = nullptr;
    AlternativeFactory vanillaAlternative = nullptr;
};

BUILDER(ObjectTraits);
PRIMITIVE_FIELD(ObjectTraits, GameObjectType, gameObjectType, GameObjectType);
PRIMITIVE_FIELD(ObjectTraits, int, defaultMainColorID, DefaultMainColorID);
PRIMITIVE_FIELD(ObjectTraits, ZLayer, defaultZLayer, DefaultZLayer);
PRIMITIVE_FIELD(ObjectTraits, int, defaultZOrder, DefaultZOrder);
PRIMITIVE_FIELD(ObjectTraits, short, speedMod, SpeedMod);
SAME_NAME_BOOL_FIELD(ObjectTraits, ignoreEditorDuration);
SAME_NAME_BOOL_FIELD(ObjectTraits, isColorTrigger);
SAME_NAME_BOOL_FIELD(ObjectTraits, isSpawnableTrigger);
SAME_NAME_BOOL_FIELD(ObjectTraits, isStoppableTrigger);
SAME_NAME_BOOL_FIELD(ObjectTraits, isEditorSpawnableTrigger);
SAME_NAME_BOOL_FIELD(ObjectTraits, isEditorReserved);
SAME_NAME_BOOL_FIELD(ObjectTraits, omitTrashTexture);
SAME_NAME_BOOL_FIELD(ObjectTraits, shouldLockX);
SAME_NAME_BOOL_FIELD(ObjectTraits, shouldNotHideAnimFreeze);
SAME_NAME_BOOL_FIELD(ObjectTraits, usesFreezeAnimation);
SAME_NAME_BOOL_FIELD(ObjectTraits, usesSpecialAnimation);
CALLBACK_FIELD(ObjectTraits, OnPlayShineEffect, onPlayShineEffect, playShineEffect, PlayShineEffect, void, Function<void()>, original);
CALLBACK_FIELD(ObjectTraits, OnActionCommand, onControlIDCommand, controlIDCommand, ControlIDCommand, void, GJActionCommand, command);
CALLBACK_FIELD(ObjectTraits, OnActionCommand, onObjectGroupCommand, objectGroupCommand, ObjectGroupCommand, void, GJActionCommand, command);
CALLBACK_FIELD(ObjectTraits, AlternativeFactory, vanillaAlternative, vanillaAlternative, VanillaAlternative, AlternativeObjects, LevelEditorLayer*, editorLayer);
__FIELD_SETTER__(ObjectTraits, bool, isSpeedObject, isSpeedObject);

bool ObjectTraits::isSpeedObject() const {
    return false && m_impl->isSpeedObject;
}

bool ObjectTraits::canRotateFree() const {
    return m_impl->canRotateFree;
}