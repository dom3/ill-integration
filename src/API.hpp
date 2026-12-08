#pragma once

#include "Generated_Tags.hpp"
#include "Geode/utils/web.hpp"
#include <Geode/Geode.hpp>
#include <arc/future/Future.hpp>
#include <cstdint>
#include <vector>

#define API_URL "https://api.impossiblelevels.com/api"

using namespace geode::prelude;

struct ImpossibleLevel {
	// std::string name;
	std::string levelId;
	bool unavailable = false;
	intmax_t rank;
	std::vector<intmax_t> creatorIds;
	std::vector<intmax_t> tagIds;
	std::map<int, Tag> tags;
	intmax_t fps;
	std::string versionPossible;
};

struct Creator {
	std::string name;
};

// https://stackoverflow.com/questions/1008019/how-do-you-implement-the-singleton-design-pattern
class ImpossibleAPI {
  private:
	ImpossibleAPI();
	~ImpossibleAPI();

	arc::Future<web::WebResponse> get(std::string endpoint);
	arc::Future<Result<std::vector<ImpossibleLevel>>> getLevels();
	arc::Future<Result<std::map<intmax_t, Creator>>> getCreators();

  public:
	static ImpossibleAPI &get();
	ImpossibleAPI(ImpossibleAPI const &) = delete;
	void operator=(ImpossibleAPI const &) = delete;

	bool m_attemptingToCache = false;

	std::vector<ImpossibleLevel> m_cachedLevels;
	std::map<intmax_t, Creator> m_cachedCreators;

	std::map<std::string, ImpossibleLevel> m_loadedLevels;

	Tags *m_tags = new Tags();

	arc::Future<> refreshCache();
};