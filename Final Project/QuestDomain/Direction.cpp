#include "Direction.hpp"

Direction opposite(Direction d) {
	switch (d) {
	case Direction::North: return Direction::South;
	case Direction::South: return Direction::North;
	case Direction::East:  return Direction::West;
	case Direction::West:  return Direction::East;
	case Direction::Up:    return Direction::Down;
	case Direction::Down:  return Direction::Up;
	}
	return d;
}

std::string toString(Direction d) {
	switch (d) {
	case Direction::North: return "North";
	case Direction::South: return "South";
	case Direction::East:  return "East";
	case Direction::West:  return "West";
	case Direction::Up:    return "Up";
	case Direction::Down:  return "Down";
	}
	return "?";
}