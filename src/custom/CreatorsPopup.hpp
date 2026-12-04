#pragma once

#include "Geode/ui/Popup.hpp"
class CreatorsPopup : public geode::Popup {
  protected:
	bool init(std::string levelName, std::vector<std::string> creators);

	float m_width = 240.f;
	float m_height = 160.f;

  public:
	static CreatorsPopup *create(std::string levelName,
								 std::vector<std::string> creators);
};