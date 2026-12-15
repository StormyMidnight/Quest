#pragma once

#include <memory>
#include "Consumable.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Consumable> createPotion();

	std::unique_ptr<Consumable> createEnergyBar();
}