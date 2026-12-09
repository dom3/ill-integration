#include "ImpossibleListLayer.hpp"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/platform/CCPlatformMacros.h"
#include "Geode/ui/SimpleAxisLayout.hpp"

#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LoadingCircle.hpp>
#include <UIBuilder.hpp>
#include <algorithm>

using namespace geode::prelude;

#define LEVELS_PER_PAGE 10

ImpossibleListLayer *ImpossibleListLayer::create() {
	auto ret = new ImpossibleListLayer();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

CCScene *ImpossibleListLayer::scene() {
	auto ret = CCScene::create();
	AppDelegate::get()->m_runningScene = ret;
	ret->addChild(ImpossibleListLayer::create());
	return ret;
}

void ImpossibleListLayer::setPage(int newPage) {
	// TODO: make this feed into load actually idk imma just leave this here :)
	int highestPage =
		(ImpossibleAPI::get().m_cachedLevels.size() - 1) / LEVELS_PER_PAGE;
	m_page = std::min(std::max(0, newPage), highestPage);

	// a little hacky but I don't want to have to decipher what I wrote above
	// like a few days ago
	if (m_page < 0)
		m_page = 0;
	load();
}

void ImpossibleListLayer::keyBackClicked() { onBack(nullptr); }

ImpossibleListLayer::~ImpossibleListLayer() {
	auto glm = GameLevelManager::get();
	if (glm->m_levelManagerDelegate == this)
		glm->m_levelManagerDelegate = nullptr;
}

bool ImpossibleListLayer::init() {
	if (!CCLayer::init())
		return false;

	this->setID("ImpossibleListLayer"_spr);
	this->setContentSize(CCDirector::sharedDirector()->getWinSize());
	this->setAnchorPoint({0, 0});
	this->setLayout(AnchorLayout::create());

	addBackground();
	addCorners();
	// addPageMenu();
	addList();
	addBack();
	addRefresh();
	addPageShi();
	addMorePageShi();

	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	m_loadingCircle = LoadingCircle::create();
	Build<LoadingCircle>(m_loadingCircle)
		.setAnchorOpts(Anchor::BottomLeft)
		.zOrder(2);
	m_loadingCircle->setParentLayer(this);
	m_loadingCircle->setID("loading"_spr);
	m_loadingCircle->show();

	this->updateLayout();

	return true;
}

void ImpossibleListLayer::onEnterTransitionDidFinish() {
	CCLayer::onEnterTransitionDidFinish();
	this->setPage(Mod::get()->getSavedValue<float>("last_page", 0));
}

void ImpossibleListLayer::addBackground() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto bg = CCSprite::create("GJ_gradientBG.png");
	Build(bg)
		.scaleToMatch(this->getContentSize())
		.color(15, 128, 129)
		.setAnchorOpts(Anchor::Center)
		.zOrder(-2)
		.id("background"_spr)
		.parent(this);
}

void ImpossibleListLayer::addCorners() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto bottomLeftCorner =
		CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	Build(bottomLeftCorner)
		.setAnchorOpts(Anchor::BottomLeft)
		.anchorPoint(0, 0)
		.id("left-corner"_spr)
		.parent(this);

	auto bottomRightCorner =
		CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	Build(bottomRightCorner)
		.setAnchorOpts(Anchor::BottomRight)
		.anchorPoint(1, 0)
		.flipX(true)
		.id("right-corner"_spr)
		.parent(this);
}

void ImpossibleListLayer::addList() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	m_list = GJListLayer::create(nullptr, "Impossible Levels List",
								 {0, 0, 0, 180}, 356, 220, 0);
	Build(m_list)
		.move(winSize / 2.0f - m_list->getContentSize() / 2.0f)
		.zOrder(2)
		.id("list"_spr)
		.parent(this);
}

void ImpossibleListLayer::addBack() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto topLeftMenu = CCMenu::create();
	Build(topLeftMenu)
		.layout(SimpleColumnLayout::create())
		.parent(this)
		.setAnchorOpts(Anchor::TopLeft, {24, -23})
		.child(Build<CCMenuItemSpriteExtra>::create(
				   CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
				   this, menu_selector(ImpossibleListLayer::onBack))
				   .id("back-button"_spr))
		.updateLayout();
}

void ImpossibleListLayer::addRefresh() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	m_refreshBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), this,
		menu_selector(ImpossibleListLayer::onRefresh));

	auto bottomRightMenu = CCMenu::create();
	Build(bottomRightMenu)
		.layout(SimpleColumnLayout::create())
		.parent(this)
		.setAnchorOpts(Anchor::BottomRight, {-26.75f, 26.75f})
		.child(Build(m_refreshBtn).id("refresh-button"_spr))
		.updateLayout();
}

void ImpossibleListLayer::addPageShi() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto m_pageBtnMenu = CCMenu::create();
	Build(m_pageBtnMenu).parent(this).center().layout(AnchorLayout::create());

	m_leftBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"), this,
		menu_selector(ImpossibleListLayer::onPrevPage));

	auto rightSprite =
		CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
	rightSprite->setFlipX(true);

	m_rightBtn = CCMenuItemSpriteExtra::create(
		rightSprite, this, menu_selector(ImpossibleListLayer::onNextPage));

	Build(m_leftBtn)
		.setAnchorOpts(geode::Anchor::Left, {24, 0})
		.id("prev-page"_spr)
		.parent(m_pageBtnMenu);
	Build(m_rightBtn)
		.setAnchorOpts(geode::Anchor::Right, {-24, 0})
		.id("next-page"_spr)
		.parent(m_pageBtnMenu);

	m_pageBtnMenu->updateLayout();
}

void ImpossibleListLayer::addMorePageShi() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto myAwesomeMenuOnlyForPagesThoughNobodyElseIsWelcome =
		Build<CCMenu>::create().parent(this).setAnchorOpts(
			geode::Anchor::TopRight, {-17.625f, -39.5f});

	auto sprite = Build<CCSprite>::create("GJ_button_02.png").scale(0.7f);
	m_pageLabel = Label::create("?", "bigFont.fnt");
	Build(m_pageLabel)
		.scale(0.8f)
		.move(sprite->getContentSize() / 2)
		.parent(sprite);

	m_pageBtn = CCMenuItemSpriteExtra::create(
		sprite, this, menu_selector(ImpossibleListLayer::onPage));
	m_pageBtn->setAnchorPoint({0.5f, 0.5f});
	m_pageBtn->setID("page-button"_spr);
	myAwesomeMenuOnlyForPagesThoughNobodyElseIsWelcome->addChild(m_pageBtn);

	m_theCountLabel = geode::Label::create("", "goldFont.fnt");
	m_theCountLabel->setAnchorPoint({1, 1});
	m_theCountLabel->setPosition({winSize.width - 7, winSize.height - 3});
	m_theCountLabel->setScale(0.483f);
	m_theCountLabel->setID("count-label"_spr);
	this->addChild(m_theCountLabel);
}

void ImpossibleListLayer::load() {
	setLoading(true);
	auto &api = ImpossibleAPI::get();

	if (api.m_cachedLevels.empty()) {
		log::info("attempting to automatically cache levels");
		if (!m_attemptedAutoCache) {
			async::spawn(api.refreshCache(), [this]() {
				m_attemptedAutoCache = true;
				load();
			});
			return;
		} else {
			geode::createQuickPopup("Failed to load levels from ILL.",
									"Maybe the site is down? Try again later.",
									"OK");
			return;
		}
		return;
	} else {
		m_attemptedAutoCache = false;
	}

	int highestPage = (api.m_cachedLevels.size() - 1) / LEVELS_PER_PAGE;
	log::info("page {}/{}", m_page, highestPage);
	if (m_page > highestPage)
		m_page = highestPage;

	if (m_page == highestPage) {
		m_rightBtn->setVisible(false);
	} else {
		m_rightBtn->setVisible(true);
	}

	if (m_page == 0) {
		m_leftBtn->setVisible(false);
	} else {
		m_leftBtn->setVisible(true);
	}

	Mod::get()->setSavedValue("last_page", m_page);

	auto glm = GameLevelManager::get();
	glm->m_levelManagerDelegate = this;

	if (auto storedLevels = glm->getStoredOnlineLevels(
			this->createSearchObject(api.m_cachedLevels)->getKey())) {
		loadLevelsFinished(storedLevels, "", 0);
		setupPageInfo("", "");
	} else {
		glm->getOnlineLevels(this->createSearchObject(api.m_cachedLevels));
	}
}

GJSearchObject *
ImpossibleListLayer::createSearchObject(std::vector<ImpossibleLevel> levels) {
	m_loadedLevels.clear();

	auto searchObject = GJSearchObject::create(SearchType::Type19);

	const size_t offset = m_page * LEVELS_PER_PAGE;

	if (offset >= levels.size())
		return searchObject;

	const size_t count =
		std::min(static_cast<size_t>(LEVELS_PER_PAGE), levels.size() - offset);

	auto levelsInPage = std::span(levels).subspan(offset, count);

	std::string searchQuery;
	for (auto &level : levelsInPage) {
		log::info("finding level: {}", level.levelId);

		// TODO: show unavailable levels as like a "download" button or
		// something (maybe auto-download in the future but lwk too much work)
		if (level.unavailable) {
			log::warn("{} unavailable", level.levelId);
			continue;
		}

		searchQuery.append(level.levelId);
		m_loadedLevels.push_back(level);
		if (level.levelId != levelsInPage.back().levelId) {
			searchQuery.append(",");
		}
	}
	searchObject->m_searchQuery = searchQuery;
	return searchObject;
}

void ImpossibleListLayer::setLoading(bool isLoading) {
	m_pageLabel->setString(fmt::to_string(m_page + 1).c_str());
	m_loadingCircle->setVisible(isLoading);

	m_leftBtn->setVisible(!isLoading);
	m_rightBtn->setVisible(!isLoading);

	if (m_list && m_list->m_listView)
		m_list->m_listView->setVisible(!isLoading);
	m_refreshBtn->setVisible(!isLoading);
	m_pageBtn->setVisible(!isLoading);
}

void ImpossibleListLayer::onBack(CCObject *) { CCDirector::get()->popScene(); }

void ImpossibleListLayer::onRefresh(CCObject *) {
	ImpossibleAPI::get().m_cachedLevels.clear();
	load();
}

void ImpossibleListLayer::onPrevPage(CCObject *) { setPage(m_page - 1); }

void ImpossibleListLayer::onNextPage(CCObject *) { setPage(m_page + 1); }

void ImpossibleListLayer::onPage(CCObject *) {
	auto popup = SetIDPopup::create(
		m_page + 1, 1,
		(ImpossibleAPI::get().m_cachedLevels.size() + (LEVELS_PER_PAGE - 1)) /
			LEVELS_PER_PAGE,
		"Go to Page", "Go", true, 1, 60.0f, false, false);
	popup->m_delegate = this;
	popup->show();
}

void ImpossibleListLayer::loadLevelsFinished(cocos2d::CCArray *levels,
											 const char *key, int type) {
	ImpossibleAPI::get().m_loadedLevels.clear();

	// First for-i loop in YEARS
	// ..and it's ASS!!
	for (int i = 0; i < levels->count(); i++) {
		auto gjLevel = static_cast<GJGameLevel *>(levels->objectAtIndex(i));
		for (auto level : m_loadedLevels) {
			std::string level_id = std::to_string(gjLevel->m_levelID.value());
			if (level.levelId != level_id)
				continue;
			ImpossibleAPI::get().m_loadedLevels.emplace(level_id, level);
			continue;
		}
	}

	if (auto listView = m_list->m_listView) {
		listView->removeMeAndCleanup();
	}
	setLoading(false);
	auto listView =
		CustomListView::create(levels, BoomListType::Level, 220, 356);
	m_list->addChild(listView, 6, 9);
	m_list->m_listView = listView;
}

void ImpossibleListLayer::loadLevelsFailed(const char *key, int type) {
	setLoading(false);
	log::warn("loadLevelsfailed() {}", key);
	auto popup = geode::createQuickPopup(
		"Failed to load levels.", "Try refreshing the page or try again later.",
		"OK");
}

void ImpossibleListLayer::setIDPopupClosed(SetIDPopup *, int page) {
	setPage(page - 1);
}

void ImpossibleListLayer::setupPageInfo(std::string, const char *) {
	int start = (m_page * LEVELS_PER_PAGE) + 1;
	int end = ((m_page + 1) * LEVELS_PER_PAGE);
	m_theCountLabel->setString(
		fmt::format("{} to {} of {}", start, end,
					ImpossibleAPI::get().m_cachedLevels.size())
			.c_str());
}
