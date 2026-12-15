#pragma once

#include <memory>
#include "Scene.hpp"

namespace GameObjectsLib
{

#pragma region PlainsLevel
	// Valley Scene
	const std::string VALLEY_SCENE_ID = "valley";
	const std::string VALLEY_SCENE_NAME = "Valley";

	// Stone Arch Scene
	const std::string STONEARCH_SCENE_ID = "stone arch";
	const std::string STONEARCH_SCENE_NAME = "Stone Arch";

	// Brook Scene
	const std::string BROOK_SCENE_ID = "brook";
	const std::string BROOK_SCENE_NAME = "Brook";

	// Cave Entrance Scene
	const std::string CAVE_ENTRANCE_SCENE_ID = "cave entrance";
	const std::string CAVE_ENTRANCE_SCENE_NAME = "Cave Entrance";

	// Cave Scene
	const std::string CAVE_SCENE_ID = "cave";
	const std::string CAVE_SCENE_NAME = "Cave";

	// Cave Scene
	const std::string CAVE_BELLY_SCENE_ID = "cave belly";
	const std::string CAVE_BELLY_SCENE_NAME = "Cave Belly";

	std::unique_ptr<Scene>createValleyScene();
	std::unique_ptr<Scene>createStoneArchScene();
	std::unique_ptr<Scene>createBrook();
	std::unique_ptr<Scene>createCaveEntrance();
	std::unique_ptr<Scene>createCave();
	std::unique_ptr<Scene>createCaveBelly();
#pragma endregion

#pragma region CryptLevel
	// Camp Scene
	const std::string CAMP_SCENE_ID = "camp";
	const std::string CAMP_SCENE_NAME = "Camp";
	const std::string CAMP_SCENE_DESC = 
		"The wind is howling, kicking up clouds of dust.\n\n"
		"Your fellow adventurer and friend, Myles, lies inside one of the tents gravely wounded - after"
		"a vicious encounter with a zombie.";

	// Entrance Scene
	const std::string ENTRANCE_SCENE_ID = "entrance";
	const std::string ENTRANCE_SCENE_NAME = "Crypt Entrance";

	// Entryway Scene
	const std::string ENTRYWAY_SCENE_ID = "entryway";
	const std::string ENTRYWAY_SCENE_NAME = "Entryway";

	std::unique_ptr<Scene>createCampScene();
	std::unique_ptr<Scene>createEntranceScene();
	std::unique_ptr<Scene>createEntrywayScene();
#pragma endregion

#pragma region Demo Scenes


	std::unique_ptr<Scene> createMT01();
	std::unique_ptr<Scene> createMT02();
	std::unique_ptr<Scene> createMT03();
	std::unique_ptr<Scene> createMT04();
	std::unique_ptr<Scene> createMT05();
	std::unique_ptr<Scene> createMT06();
	std::unique_ptr<Scene> createMT07();
	std::unique_ptr<Scene> createMT08();
	std::unique_ptr<Scene> createMT09();
	std::unique_ptr<Scene> createMT10();
#pragma endregion
}