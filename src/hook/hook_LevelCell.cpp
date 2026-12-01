#include <Geode/Geode.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>
#include <UIBuilder.hpp>

#include "../API.hpp"
#include "Geode/ui/Label.hpp"

using namespace geode::prelude;

#include <Geode/modify/LevelCell.hpp>
class $modify(MyLevelCell, LevelCell) {
	struct Fields {
		ImpossibleAPI &api = ImpossibleAPI::get();
		CCNode *difficulty_container;
		GJDifficultySprite *difficulty_sprite;
	};

	void loadCustomLevelCell() {
		std::string level_id = std::to_string(m_level->m_levelID);
		log::info("trying to customize {}", level_id);

		if (!m_fields->api.m_loadedLevels.contains(level_id)) {
			LevelCell::loadCustomLevelCell();
			return;
		}
		LevelCell::loadCustomLevelCell();

		m_fields->difficulty_container =
			m_mainLayer->getChildByID("difficulty-container");

		if (!m_fields->difficulty_container) {
			LevelCell::loadCustomLevelCell();
			return;
		}

		m_fields->difficulty_sprite = static_cast<GJDifficultySprite *>(
			m_fields->difficulty_container->getChildByID("difficulty-sprite"));

		if (!m_fields->difficulty_sprite) {
			LevelCell::loadCustomLevelCell();
			return;
		}

		auto impossibleLevel = m_fields->api.m_loadedLevels[level_id];

		if (impossibleLevel.unavailable) {
			LevelCell::loadCustomLevelCell();
			return;
		}

		log::info("rank {}", impossibleLevel.rank);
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
};