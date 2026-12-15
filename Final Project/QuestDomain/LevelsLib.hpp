#pragma once

#include <memory>
#include "Level.hpp"

namespace GameObjectsLib
{
	const std::string PLAINS_LEVEL_ID    = "plains";
	const std::string PLAINS_LEVEL_NAME  = "Plains";

	std::unique_ptr<Level>createPlainsLevel();

	const std::string CRYPT_LEVEL_ID = "crypt";
	const std::string CRYPT_LEVEL_NAME = "Crypt";
	const std::string CRYPT_LEVEL_DESC = 
		"Crypt of the mummy lord. Wondrous treasures await only the bravest of adventurers.";

	std::unique_ptr<Level>createCryptLevel();

	const std::string GLASSTEETH_LEVEL_ID = "plains";
	const std::string GLASSTEETH_LEVEL_NAME = "Plains";

	std::unique_ptr<Level>createGlassTeethLevel();
}