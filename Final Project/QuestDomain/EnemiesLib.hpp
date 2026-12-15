#pragma once

#include <memory>
#include "Enemy.hpp"
#include "Note.hpp"
#include "ConsoleTools.hpp"

namespace GameObjectsLib 
{
	const std::string YOUNG_TROLL_ENEMY_ID = "young troll";
	const std::string YOUNG_TROLL_ENEMY_NAME = "Young Troll";

	const std::string ADULT_TROLL_ENEMY_ID = "adult troll";
	const std::string ADULT_TROLL_ENEMY_NAME = "Adult Troll";

	const std::string RAT_ENEMY_ID = "rat";
	const std::string RAT_ENEMY_NAME = "Rat";
	const std::string RAT_ENEMY_DESC = "A huge rat. Can be dealt with easily.";

	const std::string ZOMBIE_ENEMY_ID = "zombie";
	const std::string ZOMBIE_ENEMY_NAME = "Zombie";
	const std::string ZOMBIE_ENEMY_DESC = "A stumbling corpse.";

	const std::vector<std::string> ZOMBIE_ENEMY_LINES =
	{
		"The zombie bares his rotten teeth and bites you!"
	};

	const std::string TROLL_ENEMY_DESC = "A vicious and blood-thirsty troll.";

	const std::vector<std::string> TROLL_ENEMY_LINES =
	{
		"The troll swipes at you with its claws!",
		"The troll bares its fangs and bites you!"
	};

	const std::vector<std::string> RAT_ENEMY_LINES =
	{
		"Squeak!",
		"Squeak, I say!",
		"Eh, Im walkin hea",
		"Ey imma rat"
	};

	std::unique_ptr<Enemy> createYoungTroll();
	std::unique_ptr<Enemy> createAdultTroll();
	std::unique_ptr<Enemy> createRat();
	std::unique_ptr<Enemy> createZombie();
}