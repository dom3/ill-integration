#include "ImpossibleListLayer.hpp"
#include "Geode/ui/SimpleAxisLayout.hpp"

#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/LoadingCircle.hpp>
#include <UIBuilder.hpp>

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

void ImpossibleListLayer::page(int) {}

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

	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	m_loadingCircle = LoadingCircle::create();
	Build<LoadingCircle>(m_loadingCircle)
		.setAnchorOpts(Anchor::BottomLeft)
		.zOrder(2);
	m_loadingCircle->setParentLayer(this);
	m_loadingCircle->setID("loading"_spr);
	m_loadingCircle->show();

	return true;
}

void ImpossibleListLayer::onEnterTransitionDidFinish() {
	CCLayer::onEnterTransitionDidFinish();
	this->load();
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
		CCSprite::createWithSpriteFrameName("gauntletCorner_001.png");
	Build(bottomLeftCorner)
		.setAnchorOpts(Anchor::BottomLeft)
		.move(-1, -1)
		.id("left-corner"_spr)
		.parent(this);

	auto bottomRightCorner =
		CCSprite::createWithSpriteFrameName("gauntletCorner_001.png");
	Build(bottomRightCorner)
		.setAnchorOpts(Anchor::BottomRight)
		.flipX(true)
		.move(winSize.width + 1.0f, -1.0f)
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
			geode::createQuickPopup("Failed to cache levels.",
									"Maybe ILL is down? Try again later.",
									"OK");
			return;
		}
		return;
	} else {
		m_attemptedAutoCache = false;
	}

	auto glm = GameLevelManager::get();
	glm->m_levelManagerDelegate = this;

	if (auto storedLevels = glm->getStoredOnlineLevels(
			this->createSearchObject(api.m_cachedLevels)->getKey())) {
		loadLevelsFinished(storedLevels, "", 0);
	} else {
		glm->getOnlineLevels(this->createSearchObject(api.m_cachedLevels));
	}
}

GJSearchObject *
ImpossibleListLayer::createSearchObject(std::vector<ImpossibleLevel> levels) {
	std::span<ImpossibleLevel> levelsInPage = std::span(levels).subspan(
		m_page * LEVELS_PER_PAGE, (m_page + 1) * LEVELS_PER_PAGE);

	auto searchObject = GJSearchObject::create(SearchType::Type19);
	std::string searchQuery;
	for (auto &level : levelsInPage) {
		searchQuery.append(level.levelId);
		if (level.levelId != levelsInPage.back().levelId) {
			searchQuery.append(",");
		}
	}
	searchObject->m_searchQuery = searchQuery;
	return searchObject;
}

void ImpossibleListLayer::setLoading(bool isLoading) {
	m_loadingCircle->setVisible(isLoading);
	if (m_list && m_list->m_listView)
		m_list->m_listView->setVisible(!isLoading);
	m_refreshBtn->setVisible(!isLoading);
}

void ImpossibleListLayer::onBack(CCObject *) { CCDirector::get()->popScene(); }

void ImpossibleListLayer::onRefresh(CCObject *) {
	ImpossibleAPI::get().m_cachedLevels.clear();
	load();
}

void ImpossibleListLayer::loadLevelsFinished(cocos2d::CCArray *levels,
											 const char *key, int type) {
	if (auto listView = m_list->m_listView) {
		listView->removeFromParentAndCleanup(true);
	}
	setLoading(false);
	auto listView =
		CustomListView::create(levels, BoomListType::Level, 220, 356);
	m_list->addChild(listView, 6, 9);
	m_list->m_listView = listView;
}

void ImpossibleListLayer::loadLevelsFailed(const char *key, int type) {
	setLoading(false);
	auto popup = geode::createQuickPopup(
		"Failed to load levels.", "Try refreshing the page or try again later.",
		"OK");
}
