#pragma once

#include "Item.hpp"

// Weapons determine a Character's damage output from an attack.
class Weapon : public Item {
public:
	Weapon(
		std::string id, 
		std::string name, 
		std::string desc,
		int weight = 1,
		int damage = 1)
	: Item(
		std::move(id), 
		std::move(name), 
		std::move(desc), 
		std::move(weight)),
	damage_(damage) {}

	/// <summary>
	/// Indicates weapon's damage per attack.
	/// </summary>
	int damage() const { return damage_; }

	/// <summary>
	/// Outputs cool message, but otherwise does nothing.
	/// </summary>
	std::string use(Character& user) override;

	/// <summary>
	/// Returns weapon description and damage.
	/// </summary>
	std::string describe() const override;
private:
	int damage_;
};