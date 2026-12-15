#pragma once

#include <memory>
#include "Item.hpp"

namespace GameObjectsLib
{
	const std::string FOOTPRINTS_CLUE_ID = "footprints";
	const std::string FOOTPRINTS_CLUE_NAME = "footprints";

	std::unique_ptr<Item>createFootprints()
	{
		return std::make_unique<Item>(
			FOOTPRINTS_CLUE_ID,
			FOOTPRINTS_CLUE_NAME,
			"You examine the fresh footprints closely... "
			"They are twice the size of a human's foot, and very recent. "
			"It's clear something big is in there.",
			1,
			false,
			false
		);
	}
}