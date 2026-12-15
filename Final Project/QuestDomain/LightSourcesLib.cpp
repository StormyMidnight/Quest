#include "LightSourcesLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<LightSource>createTorch()
	{
		return std::make_unique<LightSource>(
			TORCH_LIGHTSOURCE_ID,
			TORCH_LIGHTSOURCE_NAME,
			"Used torch from a sconce. Will illuminate dark rooms when lit."
		);
	}

	std::unique_ptr<LightSource>createFlashlight()
	{
		return std::make_unique<LightSource>(
			FLASHLIGHT_LIGHTSOURCE_ID,
			FLASHLIGHT_LIGHTSOURCE_NAME,
			"Futuristic technology. Makes light without fire!"
		);
	}
}