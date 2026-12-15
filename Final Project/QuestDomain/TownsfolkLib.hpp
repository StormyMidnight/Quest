#pragma once

#include "TownsFolk.hpp"

namespace GameObjectsLib
{
	const std::string MYLES_TOWNSFOLK_ID = "myles";
	const std::string MYLES_TOWNSFOLK_NAME = "Myles";
	const std::string MYLES_TOWNSFOLK_DESC = "Your friend and fellow adventurer.";

	const std::vector<std::string> MYLES_TOWNSFOLK_LINES = {
		"I'll be okay, just... let me rest here a while.",
		"Go on ahead... Once I rest up I'll catch up with you.",
		"Oh, don't forget your flashlight... Its in the pack."
	};

	std::unique_ptr<Townsfolk> createMyles();


}