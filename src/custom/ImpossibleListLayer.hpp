#pragma once

#include <Geode/Geode.hpp>

#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GJSearchObject.hpp>
#include <Geode/binding/SetIDPopup.hpp>
#include <Geode/binding/SetIDPopupDelegate.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/web.hpp>

#include <raydeeux.pages_api/PageMenu.h>

#include "../API.hpp"
#include "Geode/cocos/cocoa/CCArray.h"

using namespace geode::prelude;

// TYSM THE GOAT hiimjasmine00 :)
class ImpossibleListLayer : public CCLayer,
							LevelManagerDelegate,
							SetIDPopupDelegate {
  public:
	static ImpossibleListLayer *create();
	static CCScene *scene();

	void setPage(int newPage);
	void keyBackClicked() override;

	~ImpossibleListLayer() override;

  private:
	GJListLayer *m_list = nullptr;
	bool m_attemptedAutoCache = false;
	int m_page = 0;

	LoadingCircle *m_loadingCircle;
	CCMenuItemSpriteExtra *m_refreshBtn;
	CCMenuItemSpriteExtra *m_leftBtn;
	CCMenuItemSpriteExtra *m_rightBtn;

	CCMenuItemSpriteExtra *m_pageBtn;
	geode::Label *m_pageLabel;

	geode::Label *m_theCountLabel;

	std::vector<ImpossibleLevel> m_loadedLevels;

	bool init() override;
	void onEnterTransitionDidFinish() override;

	void addBackground();
	void addCorners();
	void addPageMenu();
	void addList();
	void addBack();
	void addRefresh();
	void addPageShi();
	void addMorePageShi();

	void load();
	GJSearchObject *createSearchObject(std::vector<ImpossibleLevel> levels);

	void setLoading(bool isLoading);

	void onBack(CCObject *);
	void onRefresh(CCObject *);
	void onPrevPage(CCObject *);
	void onNextPage(CCObject *);
	void onPage(CCObject *);

	void loadLevelsFinished(cocos2d::CCArray *levels, const char *key,
							int type) override;
	void loadLevelsFailed(const char *key, int type) override;
	void setIDPopupClosed(SetIDPopup *, int page) override;
	void setupPageInfo(std::string, const char *) override;
};