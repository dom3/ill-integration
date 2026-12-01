#include "../custom/ImpossibleListLayer.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/LevelSearchLayer.hpp>
class $modify(MyLevelSearchLayer, LevelSearchLayer) {
	bool init(int type) {
		if (!LevelSearchLayer::init(type))
			return false;

		// TODO: check for list type so we can use ILL lists
		if (type != 0)
			return true;

		auto menu = this->getChildByID("other-filter-menu");

		if (!menu) {
			// clang-format INSISTS on this being two lines
			log::warn(":clears throat: uhh, excuse me, where is the other "
					  "filter menu?");
			return true;
		}

		auto spr =
			CircleButtonSprite::createWithSprite("ILLButtonSprite.png"_spr);

		auto btn = CCMenuItemSpriteExtra::create(
			spr, this, menu_selector(MyLevelSearchLayer::onClick));

		menu->addChild(btn);
		menu->updateLayout();

		return true;
	}

	void onClick(CCObject *) {
		Mod::get()->setSavedValue<int>("last_page", 0);
		CCDirector::get()->pushScene(
			CCTransitionFade::create(0.5f, ImpossibleListLayer::scene()));
	}
};