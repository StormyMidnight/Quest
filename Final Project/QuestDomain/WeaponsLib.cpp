#include "WeaponsLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Weapon>createSword()
	{
		return std::make_unique<Weapon>(
			SWORD_WEAPON_ID,
			SWORD_WEAPON_NAME,
			"A polished and well-kept longsword. It gleams in the sunlight.",
			WEAPON_WEIGHT,
			HEAVY_DAMAGE
		);
	}

	std::unique_ptr<Weapon>createRustySword()
	{
		return std::make_unique<Weapon>(
			RUSTYSWORD_WEAPON_ID,
			RUSTYSWORD_WEAPON_NAME,
			"A dull, badly rusted longsword. Not very trusty in combat.",
			WEAPON_WEIGHT,
			MED_DAMAGE
		);
	}

	std::unique_ptr<Weapon>createRock()
	{
		return std::make_unique<Weapon>(
			ROCK_WEAPON_ID,
			ROCK_WEAPON_NAME,
			"A small rock that fits in the palm of your hand. Can be used as a weapon.",
			WEAPON_WEIGHT,
			MIN_DAMAGE
		);
	}

	std::unique_ptr<Weapon>createShovel()
	{
		return std::make_unique<Weapon>(
			SHOVEL_WEAPON_ID,
			SHOVEL_WEAPON_NAME,
			SHOVEL_WEAPON_DESC,
			WEAPON_WEIGHT,
			LIGHT_DAMAGE
		);
	}
}