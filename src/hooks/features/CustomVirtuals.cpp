#include "CustomVirtuals.hpp"
#include <object_collab.hpp>

using namespace object_collab::prelude;
using namespace geode::prelude;

bool VirtualModGameObject::isSpawnableTrigger() {
    CUSTOM_OBJECT_IMPLEMENT(this, CustomObjectInterface, custom, return custom->isTriggerObject() && custom->getTraits().isSpawnableTrigger());

    return GameObject::isSpawnableTrigger();
}

bool VirtualModGameObject::isSpecialObject() {
    CUSTOM_OBJECT_IMPLEMENT(this, CustomObjectInterface, custom, return custom->getTraits().omitTrashTexture());

    return GameObject::isSpecialObject();
}

bool VirtualModGameObject::isTrigger() {
    CUSTOM_OBJECT_IMPLEMENT(this, CustomObjectInterface, custom, return custom->isTriggerObject());

    return GameObject::isTrigger();
}

bool VirtualModGameObject::shouldLockX() {
    CUSTOM_OBJECT_IMPLEMENT(this, CustomObjectInterface, custom, {
        return custom->isTriggerObject() || custom->getTraits().shouldLockX();
    });

    return GameObject::shouldLockX();
}

void VirtualModGameObject::playShineEffect() {
    static bool skipCheck = false;

    if (skipCheck) {
        skipCheck = false;

        return GameObject::playShineEffect();
    } else CUSTOM_OBJECT_IMPLEMENT(this, CustomObjectInterface, custom, {
        const ObjectTraits& traits = custom->getTraits();

        if (traits.hasPlayShineEffect()) {
            return traits.playShineEffect([this]() {
                skipCheck = true;

                GameObject::playShineEffect();
            });
        }
    });

    GameObject::playShineEffect();
}

void VirtualModEnhancedGameObject::setupAnimationVariables() {
    EnhancedGameObject::setupAnimationVariables();

    CUSTOM_OBJECT_IMPLEMENT(this, CustomObjectInterface, custom, {
        const ObjectTraits& traits = custom->getTraits();
        const bool isFrozen = traits.usesFreezeAnimation();

        if (!isFrozen || m_disableDelayedLoop) {
            m_isDisabled2 = false;
        }

        m_visible = isFrozen;
        m_shouldNotHideAnimFreeze = traits.shouldNotHideAnimFreeze();
        m_usesSpecialAnimation = traits.usesSpecialAnimation();
    });
}