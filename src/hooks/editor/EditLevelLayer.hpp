#pragma once

#include <Geode/modify/EditLevelLayer.hpp>

class $modify(ModEditLevelLayer, EditLevelLayer) {
    $override void onEdit(cocos2d::CCObject* sender);
    $override void onPlay(cocos2d::CCObject* sender);
};