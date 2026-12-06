#include "API.hpp"
#include "Geode/loader/GameEvent.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
	log::info("Hi :3");
	async::spawn(ImpossibleAPI::get().refreshCache());
	ImpossibleAPI::get().m_tags->init();
}