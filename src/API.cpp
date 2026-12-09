#include "API.hpp"
#include "Geode/utils/async.hpp"
#include "Geode/utils/web.hpp"
#include <algorithm>
#include <matjson.hpp>

using namespace geode::prelude;

arc::Future<web::WebResponse> ImpossibleAPI::get(std::string endpoint) {
	auto req = web::WebRequest();
	req.header("Content-Type", "application/json");
	req.timeout(asp::Duration::fromSecs(5));
	auto response = co_await req.get(std::string(API_URL) + endpoint);
	co_return response;
}

// https://impossiblelevels.com/api/documentation#:~:text=GET-,/api/Levels,-Get%20all%20levels
// TODO: consult real professionals on whether or not I should not use
// /Levels/details (Im just trying to conserve requests)
// The most beautiful code I think I've ever written in my LIFE.
arc::Future<Result<std::vector<ImpossibleLevel>>> ImpossibleAPI::getLevels() {
	auto response = co_await get("/Levels/details");

	if (!response.ok()) {
		std::string code = std::to_string(response.code());
		co_return Err(code + ": " + response.string().unwrap());
	}

	auto _json = response.json();

	if (_json.err()) {
		co_return Err(_json.unwrapErr());
	}

	auto json = _json.unwrap();

	std::vector<ImpossibleLevel> levels;
	for (auto level : json) {
		auto levelData = level["level"];

		auto visible = levelData["visible"].asBool();

		if (visible.isErr()) {
			log::warn("skipping level because {}", visible.unwrapErr());
			continue;
		}

		if (!visible.unwrap())
			continue;

		// lwk new way to organize results :O
		auto _levelId = levelData["levelId"].asString();
		//   ^ underscore before to represent a result idk kinda experimental in
		//   the scene

		if (_levelId.isErr()) {
			log::warn("skipping level {} because {}",
					  level.dump(matjson::NO_INDENTATION),
					  _levelId.unwrapErr());
			continue;
		}

		bool unavailable = false;

		if (_levelId.unwrap().starts_with("https://")) {
			unavailable = true;
		}

		if (_levelId.unwrap() == "N/A") {
			unavailable = true;
		}

		// CREDIT https://stackoverflow.com/a/83538
		auto levelId = _levelId.unwrap();
		levelId.erase(remove_if(levelId.begin(), levelId.end(), isspace),
					  levelId.end());

		auto rank = levelData["rank"].asInt();

		if (rank.isErr()) {
			log::warn("skipping level because {}", rank.unwrapErr());
			continue;
		}

		auto _fps = levelData["fps"].asInt();
		if (_fps.isErr()) {
			log::warn("couldn't find fps cuz {}", _fps.unwrapErr());
			continue;
		}

		auto _versionPossible = levelData["versionPossible"].asString();
		if (_versionPossible.isErr()) {
			log::warn("couldn't find version possible cuz {}",
					  _versionPossible);
			continue;
		}

		auto _creatorIds = level["creatorIds"].as<std::vector<intmax_t>>();
		std::vector<intmax_t> creatorIds;
		if (_creatorIds.isErr()) {
			log::warn("couldn't find creators for {}", _creatorIds.unwrapErr());
		} else {
			creatorIds = _creatorIds.unwrap();
		}

		auto _tagIds = level["tagIds"].as<std::vector<intmax_t>>();
		std::map<int, Tag> hi;
		std::vector<intmax_t> tagIds;
		if (_tagIds.isErr()) {
			log::warn("couldn't find tags for {}", _tagIds.unwrapErr());
		} else {
			tagIds = _tagIds.unwrap();

			for (auto tag : m_tags->tags) {
				// why not just have vector::contains bro
				if (std::ranges::contains(tagIds, tag.first)) {
					hi.emplace(tag.first, tag.second);
				}
			}
		}

		levels.push_back(ImpossibleLevel{levelId, unavailable, rank.unwrap(),
										 creatorIds, tagIds, hi, _fps.unwrap(),
										 _versionPossible.unwrap()});
	}

	co_return Ok(levels);
}

arc::Future<Result<std::map<intmax_t, Creator>>> ImpossibleAPI::getCreators() {
	auto response = co_await get("/Creators");

	if (!response.ok()) {
		std::string code = std::to_string(response.code());
		co_return Err(code + ": " + response.string().unwrap());
	}

	auto json = response.json();

	if (json.err()) {
		co_return Err(json.unwrapErr());
	}

	std::map<intmax_t, Creator> creators;
	for (auto creator : json.unwrap()) {
		auto _id = creator["id"].asInt();
		if (_id.isErr()) {
			continue;
		}
		auto id = _id.unwrap();

		auto _name = creator["name"].asString();
		if (_name.isErr()) {
			continue;
		}

		auto name = _name.unwrap();

		creators.emplace(id, name);
	}

	co_return Ok(creators);
}

ImpossibleAPI &ImpossibleAPI::get() {
	static ImpossibleAPI instance;
	return instance;
}

arc::Future<> ImpossibleAPI::refreshCache() {
	if (m_cachedCreators.empty()) {
		auto _creators = co_await getCreators();
		if (_creators.isErr()) {
			log::error("failed to cache creators: ", _creators.unwrapErr());
		} else {
			this->m_cachedCreators = _creators.unwrap();
			log::info("cached {} creators!", m_cachedCreators.size());
		}
	}

	// _   _
	// 0   0
	//   v
	// (---)

	auto _levels = co_await getLevels();
	if (_levels.isErr()) {
		log::error("failed to cache levels: ", _levels.unwrapErr());
		co_return;
	}

	this->m_cachedLevels = _levels.unwrap();
	log::info("cached {} levels!", m_cachedLevels.size());
}

ImpossibleAPI::ImpossibleAPI() {}

ImpossibleAPI::~ImpossibleAPI() { m_cachedLevels.clear(); }