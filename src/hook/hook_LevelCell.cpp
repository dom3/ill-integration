#include <Geode/Geode.hpp>
#include <UIBuilder.hpp>

#include "../API.hpp"
#include "../custom/CreatorsPopup.hpp"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"

using namespace geode::prelude;

#define MAX_CHARACTERS 20

#include <Geode/modify/LevelCell.hpp>
class $modify(MyLevelCell, LevelCell) {
	struct Fields {
		ImpossibleAPI &api = ImpossibleAPI::get();
		CCNode *difficulty_container;
		GJDifficultySprite *difficulty_sprite;
		std::vector<std::string> creators;
		ImpossibleLevel level;
	};

	void loadCustomLevelCell() {
		std::string level_id = std::to_string(m_level->m_levelID);

		if (!m_fields->api.m_loadedLevels.contains(level_id)) {
			LevelCell::loadCustomLevelCell();
			return;
		}
		LevelCell::loadCustomLevelCell();

		auto impossibleLevel = m_fields->api.m_loadedLevels[level_id];

		if (impossibleLevel.unavailable) {
			return;
		}

		m_fields->level = impossibleLevel;

		loadRank(impossibleLevel);
		loadCreator(impossibleLevel);
		removeDumbShit();
		addFps(impossibleLevel);
		addVersion(impossibleLevel);
	}

	void loadRank(ImpossibleLevel impossibleLevel) {
		m_fields->difficulty_container =
			m_mainLayer->getChildByID("difficulty-container");

		if (!m_fields->difficulty_container) {
			return;
		}

		m_fields->difficulty_sprite = static_cast<GJDifficultySprite *>(
			m_fields->difficulty_container->getChildByID("difficulty-sprite"));

		if (!m_fields->difficulty_sprite) {
			return;
		}

		m_fields->difficulty_sprite->setVisible(false);
		auto rankLabel = Label::create(
			"#" + std::to_string(impossibleLevel.rank), "bigFont.fnt");
		rankLabel->setAlignment(Label::Alignment::Center);
		rankLabel->setLimitLabelWidth(42.0f, 0.6f, 0.1f);
		rankLabel->setLimitLabelHeight(42.0f, 0.6f, 0.1f);

		uibuilder::Build(rankLabel)
			.id("rank-label"_spr)
			.zOrder(3)
			.parent(m_fields->difficulty_container);
	}

	void loadCreator(ImpossibleLevel impossibleLevel) {
		if (impossibleLevel.creatorIds.empty())
			return;

		std::string creators;
		for (auto creator : impossibleLevel.creatorIds) {
			if (!m_fields->api.m_cachedCreators.contains(creator)) {
				continue;
			}

			// Hi :)
			auto name = m_fields->api.m_cachedCreators[creator];
			creators.append(name.name);
			// TODO: support
			m_fields->creators.push_back(name.name);
			if (creator != impossibleLevel.creatorIds.back()) {
				creators.append(", ");
			}
		}

		// TODO: make cool scrolling animation? (may be laggy)
		if (creators.size() > MAX_CHARACTERS) {
			creators.erase(MAX_CHARACTERS, creators.size());
			creators.append("...");
		}

		auto creatorName = static_cast<CCMenuItemSpriteExtra *>(
			this->m_mainMenu->getChildByID("creator-name"));

		if (!creatorName)
			return;

		auto unsafeLabel = creatorName->getChildByIndex(0);

		if (!unsafeLabel)
			return;

		auto oldSize = creatorName->getContentSize();
		auto oldPos = creatorName->getPosition();
		auto anchor = creatorName->getAnchorPoint();

		unsafeLabel->setVisible(false);

		// ????
		auto goodLabel = Label::create(creators, "goldFont.fnt");

		goodLabel->setLimitLabelWidth(320, 0.7f);
		goodLabel->setLimitLabelHeight(26, 0.7f);
		goodLabel->setAlignment(Label::Alignment::Left);
		goodLabel->setAnchorPoint({0.f, 0.5f});

		auto newSize = goodLabel->getScaledContentSize();

		creatorName->setContentSize(newSize);

		goodLabel->setPosition({0.f, newSize.height / 2.f});
		creatorName->addChild(goodLabel);

		creatorName->setPosition(
			{oldPos.x + (newSize.width - oldSize.width) * anchor.x *
							creatorName->getScaleX(),
			 oldPos.y + (newSize.height - oldSize.height) * (anchor.y - 0.5f) *
							creatorName->getScaleY()});

		creatorName->setTarget(this, menu_selector(MyLevelCell::onCreatorName));
	}

	void removeDumbShit() {
		auto highObjectIndicator =
			m_mainLayer->getChildByID("high-object-indicator");
		if (highObjectIndicator)
			highObjectIndicator->setVisible(false);

		auto copyIndicator = m_mainLayer->getChildByID("copy-indicator");
		if (copyIndicator)
			copyIndicator->setVisible(false);

		auto downloadsIcon = m_mainLayer->getChildByID("downloads-icon");
		if (downloadsIcon)
			downloadsIcon->setVisible(false);

		auto downloadsLabel = m_mainLayer->getChildByID("downloads-label");
		if (downloadsLabel)
			downloadsLabel->setVisible(false);

		auto likesIcon = m_mainLayer->getChildByID("likes-icon");
		if (likesIcon)
			likesIcon->setVisible(false);

		auto likesLabel = m_mainLayer->getChildByID("likes-label");
		if (likesLabel)
			likesLabel->setVisible(false);
	}

	// WHY is this shit not a menu
	void addFps(ImpossibleLevel level) {
		auto likesLabel = static_cast<CCLabelBMFont *>(
			this->m_mainLayer->getChildByID("length-label"));
		if (!likesLabel)
			return;
		auto endOfLikesLabel =
			likesLabel->getPositionX() + likesLabel->getScaledContentWidth();

		auto fpsIcon =
			CCSprite::createWithSpriteFrameName("GJ_sSettingsIcon_001.png");
		fpsIcon->setPosition({endOfLikesLabel + 25, 14});
		fpsIcon->setID("fps-icon"_spr);
		this->m_mainLayer->addChild(fpsIcon);

		//                                     2 = 2.2
		// TODO: maybe make generated enum for everything instead of hardcoding
		bool is22 = level.tags.contains(2);

		auto fpsLabel = geode::Label::create(fmt::to_string(level.fps) +
												 (is22 ? " TPS" : " FPS"),
											 "bigFont.fnt");
		fpsLabel->setAnchorPoint({0, 0.5f});
		fpsLabel->setAlignment(Label::Alignment::Left);
		fpsLabel->setScale(0.4f);
		fpsLabel->setPosition(
			{fpsIcon->getPositionX() + 10, fpsIcon->getPositionY()});
		fpsLabel->setID("fps-label"_spr);
		this->m_mainLayer->addChild(fpsLabel);
	}

	void addVersion(ImpossibleLevel level) {
		auto fpsLabel = static_cast<CCLabelBMFont *>(
			this->m_mainLayer->getChildByID("fps-label"_spr));
		if (!fpsLabel)
			return;
		auto endOfFpsLabel =
			fpsLabel->getPositionX() + fpsLabel->getScaledContentWidth();

		auto versionIcon =
			CCSprite::createWithSpriteFrameName("GJ_hammerIcon_001.png");
		versionIcon->setScale(0.8f);
		versionIcon->setPosition({endOfFpsLabel + 25, 14});
		versionIcon->setID("version-icon"_spr);
		this->m_mainLayer->addChild(versionIcon);

		//                                     2 = 2.2
		// TODO: maybe make generated enum for everything instead of hardcoding
		bool is22 = level.tags.contains(2);

		auto versionLabel =
			geode::Label::create(level.versionPossible, "bigFont.fnt");
		versionLabel->setAnchorPoint({0, 0.5f});
		versionLabel->setAlignment(Label::Alignment::Left);
		versionLabel->setLimitLabelSize({156.5f, 32.5f}, 0.4f, 0.2f);
		versionLabel->setPosition(
			{versionIcon->getPositionX() + 10, versionIcon->getPositionY()});
		versionLabel->setID("version-label"_spr);
		this->m_mainLayer->addChild(versionLabel);
	}

	void onCreatorName(CCObject *) {
		if (m_fields->creators.empty())
			return;
		auto creatorsPopup =
			CreatorsPopup::create(m_level->m_levelName, m_fields->creators);

		creatorsPopup->show();
	}
};