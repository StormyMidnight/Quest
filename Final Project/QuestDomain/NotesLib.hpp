#pragma once

#include <memory>
#include "Note.hpp"

namespace GameObjectsLib
{
	std::unique_ptr<Note>createLeaflet(const std::string& message);
}