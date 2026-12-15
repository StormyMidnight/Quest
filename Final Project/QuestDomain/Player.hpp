#pragma once

#include "Character.hpp"
#include "Enemy.hpp"

const std::string PLAYER_ID = "player";
const std::string PLAYER_NAME = "Player";
const std::string PLAYER_DESC = "It's you!";
const int PLAYER_MAXHEALTH  = 150;

class Player : public Character {
public:
	Player(
		std::string id = PLAYER_ID,
		std::string name = PLAYER_NAME,
		std::string desc = PLAYER_DESC,
		int maxHealth = PLAYER_MAXHEALTH)
		: 
		Character(
			std::move(id),
			std::move(name),
			std::move(desc),
			std::move(maxHealth)) {}

	/// <summary>
	/// Transition from one scene to another.
	/// Returns a string description of the next scene.
	/// </summary>
	/// <param name="dir"></param>
	/// <returns></returns>
	std::string move(Direction dir);

	/// <summary>
	/// Interact with yourself (does nothing interesting).
	/// Returns a string description.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	std::string interact(Character&) override { return "You talk to yourself."; }

	/// <summary>
	/// Find an item in the current scene and place it in your inventory (transfers ownership).
	/// Returns a string description.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	std::string take(const std::string& itemId);

	/// <summary>
	/// Find an item in your inventory and place it in the current scene (transfers ownership).
	/// Returns a string description.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	std::string drop(const std::string& itemId);

	/// <summary>
	/// Finds an item in the scene or in your inventory.
	/// Returns a string description of the item.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	std::string inspect(const std::string& itemId);

	/// <summary>
	/// Finds an item in the scene or in your inventory and 'uses' it.
	/// Returns a string description.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	std::string use(const std::string& itemId);

	/// <summary>
	/// Finds a character in the current scene and attacks them.
	/// Returns a string description.
	/// Only does damage to enemies.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	std::string attack(const std::string& cId);

	/// <summary>
	/// Attempts to flee from enemy. Uses RNG and enemy health.
	/// </summary>
	/// <param name=""></param>
	/// <returns></returns>
	bool flee(const std::string& cId, std::string& response);

	/// <summary>
	/// Returns a string description of all items in your inventory.
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] std::string inventoryList() const override;

	/// <summary>
	/// Returns a string description of player's stats - health, damage, and score.
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] std::string playerStats() const;

	/// <summary>
	/// Returns the player's score.
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] int score() const 
	{
		return score_; 
	}

	/// <summary>
	/// Adds to the player's score.
	/// </summary>
	/// <returns></returns>
	void addScore(const int pts) 
	{ 
		score_ += pts; 
	}

private:
	int score_ = 0;
	Scene* prevLocation_ = nullptr; // For fleeing encounters
};