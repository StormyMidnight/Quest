#include "EnemiesLib.hpp"
#include "WeaponsLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Enemy> createYoungTroll()
	{
		auto e = std::make_unique<Enemy>(
			YOUNG_TROLL_ENEMY_ID,
			YOUNG_TROLL_ENEMY_NAME,
			TROLL_ENEMY_DESC,
			TROLL_ENEMY_LINES,
			100,
			15
		);

		e->addItem(std::make_unique<Note>(
			"note", 
			"Note", 
			ANSI_UNDERLINETEXT + 
			"Adventurer's Journal" + 
			ANSI_RESETTEXT + 
			"\n\n" +
			ANSI_ITALICTEXT + 
			"     It's been a long day of travel. There's a cave up ahead. Going to try and hunker down in it for the night." + 
			ANSI_RESETTEXT));

		e->addItem(std::make_unique<Item>(
			"femur bone", 
			"Femur Bone", 
			"Remains of another adventurer who was not so lucky."));

		return e;
	}

	std::unique_ptr<Enemy> createAdultTroll()
	{
		auto e = std::make_unique<Enemy>(
			ADULT_TROLL_ENEMY_ID,
			ADULT_TROLL_ENEMY_NAME,
			TROLL_ENEMY_DESC,
			TROLL_ENEMY_LINES,
			200,
			25
		);

		return e;
	}

	std::unique_ptr<Enemy> createRat()
	{
		return std::make_unique<Enemy>(
			RAT_ENEMY_ID,
			RAT_ENEMY_NAME,
			RAT_ENEMY_DESC,
			RAT_ENEMY_LINES,
			1500,
			5
		);
	}

	std::unique_ptr<Enemy> createZombie() 
	{
		auto e = std::make_unique<Enemy>(
			ZOMBIE_ENEMY_ID,
			ZOMBIE_ENEMY_NAME,
			ZOMBIE_ENEMY_DESC,
			ZOMBIE_ENEMY_LINES,
			50,
			5
		);

		e->addItem(GameObjectsLib::createSword());
		return e;
	}
}