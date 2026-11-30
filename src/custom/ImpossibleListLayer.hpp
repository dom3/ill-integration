#pragma once

#include <Geode/Geode.hpp>

#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GJSearchObject.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/web.hpp>

#include <raydeeux.pages_api/PageMenu.h>

#include "../API.hpp"

using namespace geode::prelude;

// I 🩷 hiimjasmine00 :)
class ImpossibleListLayer : public CCLayer, LevelManagerDelegate {
  public:
	static ImpossibleListLayer *create();
	static CCScene *scene();

	void page(int);
	void keyBackClicked() override;

	~ImpossibleListLayer() override;

  private:
	GJListLayer *m_list = nullptr;
	bool m_attemptedAutoCache = false;
	int m_page = 0;
	LoadingCircle *m_loadingCircle;
	CCMenuItemSpriteExtra *m_refreshBtn;

	bool init() override;
	void onEnterTransitionDidFinish() override;

	void addBackground();
	void addCorners();
	void addPageMenu();
	void addList();
	void addBack();
	void addRefresh();

	void load();
	GJSearchObject *createSearchObject(std::vector<ImpossibleLevel> levels);

	void setLoading(bool isLoading);

	void onBack(CCObject *);
	void onRefresh(CCObject *);
	void loadLevelsFinished(cocos2d::CCArray *levels, const char *key,
							int type) override;
	void loadLevelsFailed(const char *key, int type) override;
};