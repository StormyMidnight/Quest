#pragma once

#include <memory>
#include "Weapon.hpp"

namespace GameObjectsLib
{
	// Excaliber Weapon
	const std::string SWORD_WEAPON_ID      = "sword";
	const std::string SWORD_WEAPON_NAME    = "Sword";

	// Rusty Sword Weapon
	const std::string RUSTYSWORD_WEAPON_ID     = "rusty sword";
	const std::string RUSTYSWORD_WEAPON_NAME   = "Rusty Sword";

	// Rock Weapon
	const std::string ROCK_WEAPON_ID           = "rock";
	const std::string ROCK_WEAPON_NAME         = "Rock";

	// Shovel Weapon
	const std::string SHOVEL_WEAPON_ID = "shovel";
	const std::string SHOVEL_WEAPON_NAME = "Shovel";
	const std::string SHOVEL_WEAPON_DESC = "Small utility shovel. Very effective against dirt, but not enemies.";

	// Weapon defaults
	const int WEAPON_WEIGHT = 1;

	const int MIN_DAMAGE = 1;
	const int LIGHT_DAMAGE = 10;
	const int MED_DAMAGE = 25;
	const int HEAVY_DAMAGE = 50;
	const int MASSIVE_DAMAGE = 100;

	std::unique_ptr<Weapon>createSword();
	std::unique_ptr<Weapon>createRustySword();
	std::unique_ptr<Weapon>createRock();
	std::unique_ptr<Weapon>createShovel();
}