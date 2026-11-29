#pragma once

#include <Geode/Geode.hpp>

#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/web.hpp>

#include <raydeeux.pages_api/PageMenu.h>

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

	bool init() override;

	void addBackground();
	void addCorners();
	void addPageMenu();
	void addList();
	void addBack();

	void load();

	void onBack(CCObject *);
};