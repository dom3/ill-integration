
// Last generated 2026-12-06 17:00:21.554424

#pragma once
#include <string>
#include <unordered_map>

struct Tag {
	int id;
	std::string name;
	bool inTitle;
	bool isAnnotation;
	bool isDifficulty;
	std::string description;
};

class Tags {
  public:
	std::map<int, Tag> tags;
	void init() {

		tags.emplace(112, Tag({112, "<2.1", false, false, false,
							   "The listed FPS for this level is for a version "
							   "of the game earlier than 2.1. (This level does "
							   "not work on 2.1 or later)."}));

		tags.emplace(32, Tag({32, "2.1", false, false, false,
							  "This level is only possible on the 2.1 version "
							  "of the game."}));

		tags.emplace(
			2, Tag({2, "2.2", false, false, false,
					"This level is possible on the 2.2 version of the game."}));

		tags.emplace(1, Tag({1, "2 Player", false, false, false,
							 "Levels that contain two separate players that "
							 "need to be independently controlled."}));

		tags.emplace(48, Tag({48, "Alignments", false, false, true,
							  "For levels with challenging alignments."}));

		tags.emplace(131, Tag({131, "Bossfight", false, false, true,
							   "For levels containing a boss fight"}));

		tags.emplace(35, Tag({35, "Chokepoints", false, false, true,
							  "For levels with difficult chokepoints."}));

		tags.emplace(136, Tag({136, "Counters", false, false, true,
							   "For levels with input counters"}));

		tags.emplace(36, Tag({36, "Duals", false, false, true,
							  "For challenging dual gameplay."}));

		tags.emplace(102, Tag({102, "Epilepsy Warning", false, true, false,
							   "Levels that contain flashing lights or "
							   "epilepsy-inducing visuals."}));

		tags.emplace(37, Tag({37, "Fast Paced", false, false, true,
							  "For challenging fast paced gameplay."}));

		tags.emplace(9, Tag({9, "Former Hardest Level", false, false, false,
							 "Levels that were never full top 1s due to not "
							 "receiving a rating in time."}));

		tags.emplace(
			100, Tag({100, "Former Hardest Rated Level", false, false, false,
					  "Former hardest rated levels that were not legitimately "
					  "verified via its normal route at the time of rating."}));

		tags.emplace(
			6, Tag({6, "Former ILL Top 1", false, false, false,
					"Levels which used to be the hardest level on the "
					"Impossible Levels List, whether retrospective or not."}));

		tags.emplace(10, Tag({10, "Formerly Rated", false, false, false,
							  "Levels that used to be rated, but have since "
							  "been unrated."}));

		tags.emplace(11, Tag({11, "Former Top 1", false, true, false,
							  "Levels that used to be the hardest "
							  "simultaneously rated and verified level."}));

		tags.emplace(155, Tag({155, "Frame Perfects", false, false, true,
							   "Difficulty"}));

		tags.emplace(38,
					 Tag({38, "High CPS", false, false, true,
						  "For levels with high clicks per second gameplay."}));

		tags.emplace(25, Tag({25, "Historical Significance", false, true, false,
							  "Levels significant to the history of the List "
							  "and impossible levels. Subject to gameplay and "
							  "decoration quality exemptions."}));

		tags.emplace(
			26, Tag({26, "ILL CC Winner", false, true, false,
					 "Levels that have won past ILL creator contest events."}));

		tags.emplace(
			98,
			Tag({98, "Lowest TPS", false, false, false,
				 "For levels whose listed TPS is the lowest that level is "
				 "possible on. Meant for levels over 240FPS and have had "
				 "extensive testing & evidence made to certify the claim."}));

		tags.emplace(113, Tag({113, "Macrobuffs", false, false, true,
							   "For levels with lots of macrobuffs."}));

		tags.emplace(
			27, Tag({27, "Marked for Removal", false, true, false,
					 "Levels that have this tag will be removed due to "
					 "breaking one or more rules. The removal will occur after "
					 "3 days of this tag being applied to a level."}));

		tags.emplace(28, Tag({28, "Megaupdate", true, false, false,
							  "Temporary tag for Megaupdate levels."}));

		tags.emplace(39, Tag({39, "Memory", false, false, true,
							  "For challenging memory gameplay."}));

		tags.emplace(132, Tag({132, "Minigame", false, false, true,
							   "For levels that are a minigame or contain a "
							   "part that is a minigame"}));

		tags.emplace(45, Tag({45, "MINUSwave", false, false, true,
							  "For levels featuring a MINUSwave."}));

		tags.emplace(
			151, Tag({151, "Nerve Control", false, false, true, "Difficulty"}));

		tags.emplace(150,
					 Tag({150, "Nine Circles", false, false, true,
						  "For levels that make use of the “Nine Circles” "
						  "effect / have “Nine Circles”-style gameplay."}));

		tags.emplace(5, Tag({5, "Old Version", true, false, false,
							 "A level which is the older version of another "
							 "level, typically referring to copies of a level "
							 "that have since been updated."}));

		tags.emplace(
			33, Tag({33, "Provisional", false, false, false,
					 "Indicates that the level’s difficulty ranking is based "
					 "on limited or outdated information, such as past "
					 "playthrough impressions or low-quality footage. The "
					 "ranking may change if the level becomes accessible again "
					 "for accurate evaluation."}));

		tags.emplace(111,
					 Tag({111, "Quality Exemption", false, true, false,
						  "Levels that aren't deemed significant to the list's "
						  "history but are included on this list for one "
						  "reason or another, this is to help protect a level "
						  "from sudden removal by a Quality Control poll."}));

		tags.emplace(
			8, Tag({8, "Rated", false, false, false,
					"Levels which are currently rated in Geometry Dash."}));

		tags.emplace(31, Tag({31, "Reference Point", true, false, false,
							  "Not List Worthy, used for more accurate "
							  "estimates and only more accurate estimated."}));

		tags.emplace(
			114,
			Tag({114, "Snaps", false, false, true,
				 "For levels with timings that rely on horizontal snapping."}));

		tags.emplace(156,
					 Tag({156, "Swifts", false, false, true, "Difficulty"}));

		tags.emplace(51,
					 Tag({51, "Tentative Placement", false, false, false,
						  "Levels that do not have many estimations, leaving "
						  "their placement on the List somewhat inaccurate."}));

		tags.emplace(42, Tag({42, "Timings", false, false, true,
							  "Levels that contain challenging timings."}));

		tags.emplace(7, Tag({7, "Top 1", true, false, false,
							 "The current hardest level according to "
							 "Pointercrate's Demonlist."}));

		tags.emplace(50, Tag({50, "Unfixed", true, false, false, ""}));

		tags.emplace(
			4, Tag({4, "Unnerfed", true, false, false,
					"Older, harder version of another pre-existing level."}));

		tags.emplace(3, Tag({3, "Unreleased", true, false, false,
							 "Levels which are not publicly uploaded onto GD "
							 "servers. The level may have a non-public copy or "
							 "may exist solely in video format."}));

		tags.emplace(40, Tag({40, "XXL", false, false, true,
							  "When difficulty resides in nerve control."}));
	}
};
