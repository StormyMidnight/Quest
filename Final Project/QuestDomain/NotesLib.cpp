#include "NotesLib.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Note>createLeaflet(const std::string& message)
	{
		return std::make_unique<Note>(
			"leaflet",
			"Leaflet",
			message
		);
	}
}