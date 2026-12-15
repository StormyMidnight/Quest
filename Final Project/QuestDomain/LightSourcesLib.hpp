#pragma once

#include <memory>
#include "LightSource.hpp"

namespace GameObjectsLib
{
	const std::string TORCH_LIGHTSOURCE_ID   = "torch";
	const std::string TORCH_LIGHTSOURCE_NAME = "Torch";

	const std::string FLASHLIGHT_LIGHTSOURCE_ID = "flashlight";
	const std::string FLASHLIGHT_LIGHTSOURCE_NAME = "Flashlight";

	std::unique_ptr<LightSource>createTorch();
	std::unique_ptr<LightSource>createFlashlight();
}