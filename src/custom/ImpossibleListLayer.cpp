#include "ImpossibleListLayer.hpp"
#include "../API.hpp"
#include "raydeeux.pages_api/PagesAPI.h"

using namespace geode::prelude;

ImpossibleListLayer *ImpossibleListLayer::create() {
	auto ret = new ImpossibleListLayer();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

CCScene *ImpossibleListLayer::scene() {
	auto ret = CCScene::create();
	AppDelegate::get()->m_runningScene = ret;
	ret->addChild(ImpossibleListLayer::create());
	return ret;
}

void ImpossibleListLayer::page(int) {}

void ImpossibleListLayer::keyBackClicked() { onBack(this); }

ImpossibleListLayer::~ImpossibleListLayer() {
	auto glm = GameLevelManager::get();
	if (glm->m_levelManagerDelegate == this)
		glm->m_levelManagerDelegate = nullptr;
}

bool ImpossibleListLayer::init() {
	if (!CCLayer::init())
		return false;

	this->setID("ImpossibleListLayer"_spr);

	addBackground();
	addCorners();
	addPageMenu();
	addList();
	addBack();

	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	return true;
}

void ImpossibleListLayer::addBackground() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint({0, 0});
	bg->setPosition({-5, -5});

	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);

	bg->setZOrder(-2);
	bg->setTag(-1);
	bg->setColor({0, 102, 255});
	bg->setID("background");

	addChild(bg);
}

void ImpossibleListLayer::addCorners() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto bottomLeftCorner =
		CCSprite::createWithSpriteFrameName("gauntletCorner_001.png");
	bottomLeftCorner->setPosition({-1.0f, -1.0f});
	bottomLeftCorner->setAnchorPoint({0.0f, 0.0f});
	bottomLeftCorner->setID("left-corner");
	addChild(bottomLeftCorner);

	auto bottomRightCorner =
		CCSprite::createWithSpriteFrameName("gauntletCorner_001.png");
	bottomRightCorner->setPosition({winSize.width + 1.0f, -1.0f});
	bottomRightCorner->setAnchorPoint({1.0f, 0.0f});
	bottomRightCorner->setFlipX(true);
	bottomRightCorner->setID("right-corner");
	addChild(bottomRightCorner);
}

void ImpossibleListLayer::addPageMenu() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto menu = CCMenu::create();
	menu->setAnchorPoint({0, 0});
	menu->setContentSize(winSize);
	menu->setPosition(0, 0);

	auto pageMenu = static_cast<PageMenu *>(menu);

	pageMenu->setPaged(9, PageOrientation::HORIZONTAL, 422);

	// addChild(pageMenu);
}

void ImpossibleListLayer::addList() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	m_list = GJListLayer::create(nullptr, "Impossible Levels List",
								 {0, 0, 0, 180}, 356, 220, 0);
	m_list->setPosition(winSize / 2.0f - m_list->getContentSize() / 2.0f);
	m_list->setID("list"_spr);
	addChild(m_list, 2);
}

void ImpossibleListLayer::addBack() {
	auto winSize = CCDirector::sharedDirector()->getWinSize();

	auto backBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), this,
		menu_selector(ImpossibleListLayer::onBack));
	backBtn->setPosition({25.0f, winSize.height - 25.0f});
	backBtn->setID("back-button");
	this->addChild(backBtn);
}

void ImpossibleListLayer::load() {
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
			// TODO: display error
		}
		return;
	}
}

void ImpossibleListLayer::onBack(CCObject *) {
	CCDirector::get()->popSceneWithTransition(0.5f, kPopTransitionFade);
}
