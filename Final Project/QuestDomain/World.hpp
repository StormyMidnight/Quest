#pragma once

#include <map>

#include "GameObject.hpp"
#include "Level.hpp"
#include "Player.hpp"

// Owns, and manages Levels.
// Creates, owns, and manages Player.
class World : public GameObject {
public:
	World(
		std::string id,
		std::string name,
		std::string desc,
		std::vector<std::unique_ptr<Level>> levels,
		std::string playerName = PLAYER_NAME)
		: GameObject(
			std::move(id),
			std::move(name),
			std::move(desc)) 
	{
		//fillLevels(levels);
		player_ = std::make_unique<Player>(playerName);
	}

	void addLevel(std::unique_ptr<Level> level);
	void removeLevel(const std::string levelId_);
	void travel(const std::string levelId_);

private:
	std::unique_ptr<Player> player_;
	std::map<std::string, std::unique_ptr<Level>> levels_;
	std::string currentLevelId_;

	//void fillLevels(std::vector<std::unique_ptr<Level>> levels);
};