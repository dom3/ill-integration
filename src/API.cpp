#include "API.hpp"
#include "Geode/utils/async.hpp"
#include "Geode/utils/web.hpp"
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
arc::Future<Result<std::vector<ImpossibleLevel>>> ImpossibleAPI::getLevels() {
	auto response = co_await get("/Levels");

	if (!response.ok()) {
		std::string code = std::to_string(response.code());
		co_return Err(code + ": " + response.string().unwrap());
	}

	auto json = response.json();

	if (json.err()) {
		co_return Err(json.unwrapErr());
	}

	std::vector<ImpossibleLevel> levels;
	for (auto level : json.unwrap()) {
		auto visible = level["visible"].asBool();

		if (visible.isErr()) {
			log::warn("skipping level because {}", visible.unwrapErr());
			continue;
		}

		if (!visible.unwrap())
			continue;

		auto levelId = level["levelId"].asString();

		if (levelId.isErr()) {
			log::warn("skipping level {} because {}",
					  level.dump(matjson::NO_INDENTATION), levelId.unwrapErr());
			continue;
		}

		bool unavailable = false;

		if (levelId.unwrap().starts_with("https://")) {
			unavailable = true;
		}

		auto rank = level["rank"].asInt();

		if (rank.isErr()) {
			log::warn("skipping level because {}", rank.unwrapErr());
			continue;
		}

		levels.push_back(
			ImpossibleLevel{levelId.unwrap(), unavailable, rank.unwrap()});
	}

	co_return Ok(levels);
}

ImpossibleAPI &ImpossibleAPI::get() {
	static ImpossibleAPI instance;
	return instance;
}

arc::Future<> ImpossibleAPI::refreshCache() {
	auto res = co_await getLevels();
	if (res.isErr()) {
		log::error("failed to cache levels: ", res.unwrapErr());
		co_return;
	}

	this->m_cachedLevels = res.unwrap();
	log::info("cached {} levels!", m_cachedLevels.size());
}

ImpossibleAPI::ImpossibleAPI() {}

ImpossibleAPI::~ImpossibleAPI() { m_cachedLevels.clear(); }
