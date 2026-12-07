#pragma once

#include <Geode/modify/PurchaseItemPopup.hpp>

class $modify(DeltarunePurchaseItemPopup, PurchaseItemPopup) {
    struct Fields {
        FLAlertLayer* quickPopup = nullptr;
        bool disableChanges = false;
    };
    void handlePurchasePopup();
    void onCancel();
    void onBuy();
    bool init(GJStoreItem* p0);
};