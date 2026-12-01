#pragma once

#include "Geode/utils/web.hpp"
#include <Geode/Geode.hpp>
#include <arc/future/Future.hpp>
#include <vector>

#define API_URL "https://api.impossiblelevels.com/api"

using namespace geode::prelude;

struct ImpossibleLevel {
	// std::string name;
	std::string levelId;
	bool unavailable = false;
	intmax_t rank;
};

// https://stackoverflow.com/questions/1008019/how-do-you-implement-the-singleton-design-pattern
class ImpossibleAPI {
  private:
	ImpossibleAPI();
	~ImpossibleAPI();

	arc::Future<web::WebResponse> get(std::string endpoint);
	arc::Future<Result<std::vector<ImpossibleLevel>>> getLevels();

  public:
	static ImpossibleAPI &get();
	ImpossibleAPI(ImpossibleAPI const &) = delete;
	void operator=(ImpossibleAPI const &) = delete;

	bool m_attemptingToCache = false;

	std::vector<ImpossibleLevel> m_cachedLevels;
	std::map<std::string, ImpossibleLevel> m_loadedLevels;

	arc::Future<> refreshCache();
};