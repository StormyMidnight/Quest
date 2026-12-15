#pragma once

#include <memory>
#include "Container.hpp"
#include "Note.hpp"

namespace GameObjectsLib
{
	const std::string BACKPACK_CONTAINER_ID   = "backpack";
	const std::string BACKPACK_CONTAINER_NAME = "Backpack";
	const std::string BACKPACK_CONTAINER_DESC =
		"Your personal backpack. An adventurer should never leave home without one!";

	std::unique_ptr<Container> createBackpack();
}