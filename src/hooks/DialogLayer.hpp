#pragma once

#include <Geode/modify/DialogLayer.hpp>

class $modify(DeltaruneDialogLayer, DialogLayer) {
	struct Fields {
		DialogObject* dialogObject = nullptr;
		FLAlertLayer* alert = nullptr;
		CCLayer* dialogMainLayer = nullptr;
		bool disableChanges = false;
	};
	void displayDialogObject(DialogObject*);
	void changeDialogDesign(DialogObject*);
#ifndef GEODE_IS_IOS
	bool ccTouchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
	void keyDown(cocos2d::enumKeyCodes, double) override;
#endif
};