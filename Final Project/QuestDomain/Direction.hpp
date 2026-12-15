#pragma once

#include <string>

#include "EnumParser.hpp"

enum class Direction
{
	None,
	North,
	South,
	East,
	West,
	Up,
	Down
};

/// <summary>
/// Convert string to Direction enum
/// </summary>
template <>
struct EnumTraits<Direction>
{
	static const auto& mapping()
	{
		static const std::unordered_map<std::string_view, Direction> map
		{
			 { "north", Direction::North },
			 { "south", Direction::South },
			 { "east",  Direction::East  },
			 { "west",  Direction::West  },
			 { "up",    Direction::Up    },
			 { "down",  Direction::Down  }
		};

		return map;
	}
};

Direction opposite(Direction d);

std::string toString(Direction d);