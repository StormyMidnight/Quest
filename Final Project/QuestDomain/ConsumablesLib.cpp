#include "ConsumablesLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Consumable> createPotion()
	{
		return std::make_unique<Consumable>(
			"potion",
			"Potion",
			"A healthful elixer, sealed in a flask.",
			50
		);
	}

	std::unique_ptr<Consumable> createEnergyBar()
	{
		return std::make_unique<Consumable>(
			"energy bar",
			"Energy Bar",
			"Packed full of healthy goodness. Chocolate-flavored.",
			50
		);
	}
}