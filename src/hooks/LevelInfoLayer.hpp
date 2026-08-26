#pragma once

#include <Geode/modify/LevelInfoLayer.hpp>

class $modify(ModLevelInfoLayer, LevelInfoLayer) {
    $override void onPlay(cocos2d::CCObject* sender);
};