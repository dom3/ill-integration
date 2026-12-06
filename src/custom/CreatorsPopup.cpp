#include "CreatorsPopup.hpp"
#include "Geode/ui/Layout.hpp"

bool CreatorsPopup::init(std::string levelName,
						 std::vector<std::string> creators) {
	if (!Popup::init(m_width, m_height))
		return false;

	this->setTitle(levelName);

	// https://imgur.com/a/7eX0S4I

	auto scrollLayer = geode::ScrollLayer::create({m_width, m_height - 40});
	scrollLayer->m_contentLayer->setLayout(
		geode::ScrollLayer::createDefaultListLayout());

	// int hi = 0;
	// CREDIT
	// https://github.com/exlon360/GD-Replay-Mod/blob/main/src/ReplayUI.cpp#L291
	for (auto creator : creators) {
		auto label = geode::Label::create(creator, "chatFont.fnt");
		label->setMaxWidth(m_width);
		// auto poop = scrollLayer->getContentHeight();
		// auto poop2 = label->getLineHeight() + (label->getLineHeight() * hi);
		// label->setPosition(
		// 	{scrollLayer->getContentWidth() / 2, (poop - poop2) + 7});
		label->setMaxWidth(scrollLayer->getContentWidth());
		scrollLayer->m_contentLayer->addChild(label);

		// hi++;
	}

	scrollLayer->m_contentLayer->updateLayout();
	scrollLayer->moveToTop();

	m_mainLayer->addChildAtPosition(scrollLayer, geode::Anchor::Center);
	scrollLayer->setAnchorPoint({0.5f, 1.0f});
	scrollLayer->setPositionY((m_height - 40));

	return true;
}

CreatorsPopup *CreatorsPopup::create(std::string levelName,
									 std::vector<std::string> creators) {
	auto ret = new CreatorsPopup();
	if (ret->init(levelName, creators)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}
