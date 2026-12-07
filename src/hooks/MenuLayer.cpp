#include "MenuLayer.hpp"

bool DeltaruneMenuLayer::init() {
    if (!MenuLayer::init())
        return false;
    geode::queueInMainThread([]() {
        geode::createQuickPopup("", "", "OK", "NOT OK", [](auto, auto){});
    });

    return true;
}