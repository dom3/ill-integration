#pragma once

#include <Geode/binding/LevelManagerDelegate.hpp>
#include <Geode/binding/SetIDPopupDelegate.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;

// I 🩷 hiimjasmine00 :)
class ImpossibleListLayer : public CCLayer, LevelManagerDelegate {
  public:
	static ImpossibleListLayer *create();
	static CCScene *scene();

	void page(int);
	void keyDown(enumKeyCodes, double) override;
	void keyBackClicked() override;

	~ImpossibleListLayer() override;

  private:
	bool init() override;

	void addBackground();
	void addCorners();
};