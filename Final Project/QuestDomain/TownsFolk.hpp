#pragma once

#include "Character.hpp"

class Townsfolk : public Character {
public:
	Townsfolk(
		std::string id, 
		std::string name, 
		std::string desc, 
		std::vector<std::string> lines)
		: Character(
			std::move(id), 
			std::move(name), 
			std::move(desc), 
			10), 
		dialogue_(std::move(lines)) {
	}

	std::string interact(Character& other) override;

private:
	std::vector<std::string> dialogue_;
	size_t next_ = 0;
};