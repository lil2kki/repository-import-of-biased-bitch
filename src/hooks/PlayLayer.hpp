#pragma once

#include <Geode/modify/PlayLayer.hpp>

class $modify(ModPlayLayer, PlayLayer) {
    $override void prepareCreateObjectsFromSetup(gd::string& levelString);
};