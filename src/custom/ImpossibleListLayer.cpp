#include "ImpossibleListLayer.hpp"
#include "Geode/cocos/layers_scenes_transitions_nodes/CCLayer.h"
#include "Geode/cocos/layers_scenes_transitions_nodes/CCScene.h"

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

void ImpossibleListLayer::keyDown(enumKeyCodes, double) {}

void ImpossibleListLayer::keyBackClicked() {
	CCDirector::get()->popSceneWithTransition(0.5f, kPopTransitionFade);
}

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
