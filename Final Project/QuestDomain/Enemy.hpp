#pragma once

#include "Character.hpp"

class Enemy : public Character {
public:
	Enemy(
		std::string id, 
		std::string name, 
		std::string desc,
		std::vector<std::string> lines,
		int hp, 
		int damage)
		: Character(
			std::move(id), 
			std::move(name), 
			std::move(desc),
			hp)
	{
		lines_ = lines;
		damage_ = damage;
	}

	/// <summary>
	/// Maximum damage an enemy can do per hit.
	/// </summary>
	[[nodiscard]] int attackPower() const override { return damage_; }

	/// <summary>
	/// Returns a random enemy line.
	/// </summary>
	std::string interact(Character& other) override;

	/// <summary>
	/// Executes enemy turn. Returns description.
	/// </summary>
	std::string takeTurn(Character& target);

	/// <summary>
	/// Displays list of items enemy is carrying.
	/// </summary>
	std::string inventoryList() const override;

private:
	std::vector<std::string> lines_;
	int damage_;

	std::string getRandLine();
};