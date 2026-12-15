#include "ScenesLib.hpp"

namespace GameObjectsLib
{
#pragma region PlainsLevel

	std::unique_ptr<Scene>createValleyScene()
	{
		return std::make_unique<Scene>(
			VALLEY_SCENE_ID,
			VALLEY_SCENE_NAME,
			"Golden light fills a valley of terraced pasture and scattered cypress trees. "
		);
	}

	std::unique_ptr<Scene>createStoneArchScene()
	{
		return std::make_unique<Scene>(
			STONEARCH_SCENE_ID,
			STONEARCH_SCENE_NAME,
			"You stand before the weathered stone arch, its upper surface worn smooth by generations of hands. "
		);
	}

	std::unique_ptr<Scene>createBrook()
	{
		return std::make_unique<Scene>(
			BROOK_SCENE_ID,
			BROOK_SCENE_NAME,
			"A crystal clear brook snakes along the horizon. The water is so clean you can easily see the bottom. "
		);
	}

	std::unique_ptr<Scene>createCaveEntrance()
	{
		return std::make_unique<Scene>(
			CAVE_ENTRANCE_SCENE_ID,
			CAVE_ENTRANCE_SCENE_NAME,
			"You arrive at the cave entrance. The area in front is well-cleared, and dozens of footprints lead in and out. Some of them appear fresh. "
		);
	}

	std::unique_ptr<Scene>createCave()
	{
		return std::make_unique<Scene>(
			CAVE_SCENE_ID,
			CAVE_SCENE_NAME,
			"As you make your way inside the cave, you slip on mud and slide further down, landing hard on cold, unforgiving stone. "
			"You look back and realize, that it will be impossible to return the way you came. "
		);
	}

	std::unique_ptr<Scene>createCaveBelly()
	{
		return std::make_unique<Scene>(
			CAVE_BELLY_SCENE_ID,
			CAVE_BELLY_SCENE_NAME,
			"As you move further down, you begin to hear heavy breathing. "
			"There's a troll asleep in the corner. Piles of bones and corpses surround him."
		);
	}
#pragma endregion

#pragma region CryptLevel
	std::unique_ptr<Scene>createCampScene() {
		return std::make_unique<Scene>(
			CAMP_SCENE_ID,
			CAMP_SCENE_NAME,
			CAMP_SCENE_DESC
		);
	}

	std::unique_ptr<Scene>createEntranceScene()
	{
		return std::make_unique<Scene>(
			ENTRANCE_SCENE_ID,
			ENTRANCE_SCENE_NAME,
			""
		);
	}

	std::unique_ptr<Scene>createEntrywayScene() 
	{
		return std::make_unique<Scene>(
			ENTRYWAY_SCENE_ID,
			ENTRYWAY_SCENE_NAME,
			""
		);
	}
#pragma endregion
}