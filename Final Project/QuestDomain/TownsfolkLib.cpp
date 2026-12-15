#include "TownsfolkLib.hpp"
#include "LightSourcesLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Townsfolk> createMyles()
	{
		std::unique_ptr<Townsfolk> c = 
			std::make_unique<Townsfolk>(
				MYLES_TOWNSFOLK_ID,
				MYLES_TOWNSFOLK_NAME,
				MYLES_TOWNSFOLK_DESC,
				MYLES_TOWNSFOLK_LINES
		);

		c->addItem(GameObjectsLib::createFlashlight());

		return c;
	}
}