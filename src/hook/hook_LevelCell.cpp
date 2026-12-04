#include <Geode/Geode.hpp>
#include <UIBuilder.hpp>

#include "../API.hpp"
#include "../custom/CreatorsPopup.hpp"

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
		if (!highObjectIndicator)
			return;
		highObjectIndicator->setVisible(false);

		auto copyIndicator = m_mainLayer->getChildByID("copy-indicator");
		if (!copyIndicator)
			return;
		copyIndicator->setVisible(false);
	}

	void onCreatorName(CCObject *) {
		if (m_fields->creators.empty())
			return;
		auto creatorsPopup =
			CreatorsPopup::create(m_level->m_levelName, m_fields->creators);

		creatorsPopup->show();
	}
};