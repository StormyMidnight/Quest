#include "ContainersLib.hpp"
#include "LightSourcesLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Container>createBackpack()
	{
		std::unique_ptr<Container> pack = std::make_unique<Container>(
			BACKPACK_CONTAINER_ID,
			BACKPACK_CONTAINER_NAME,
			BACKPACK_CONTAINER_DESC
		);

		pack->put(GameObjectsLib::createFlashlight());

		return pack;
	}
}