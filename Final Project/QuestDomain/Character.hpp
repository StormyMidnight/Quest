//
// Created by marle on 10/9/2026.
//

#pragma once
#ifndef ZORK_CHARACTER_HPP
#define ZORK_CHARACTER_HPP

#include <memory>
#include <string>
#include <random>
#include <vector>
#include <algorithm>

#include "Weapon.hpp"
#include "LightSource.hpp"
#include "GameObject.hpp"
#include "Item.hpp"
#include "Direction.hpp"

class Scene;

class Character : public GameObject {
public:
	Character(
		std::string id, 
		std::string name, 
		std::string desc, 
		int maxHealth)
		: GameObject(
			std::move(id), 
			std::move(name), 
			std::move(desc)), 
		maxHealth_(maxHealth), 
		health_(maxHealth) 
	{
		// Seed RNG
		std::random_device rand;
		randGen_.seed(rand());
	}

	// Stats

	/// <summary>
	/// Player health from maxHealth down to 0.
	/// At 0 health, player is dead (!isAlive()).
	/// </summary>
	[[nodiscard]] int health() const { return health_; }
	[[nodiscard]] bool isAlive() const { return health_ > 0; }

	/// <summary>
	/// Returns true if the player has an active light source.
	/// This property allows players to illuminate dark rooms.
	/// </summary>
	[[nodiscard]] bool hasLight() const;

	/// <summary>
	/// Returns value of highest damage weapon in your inventory.
	/// </summary>
	/// <returns></returns>
	[[nodiscard]] virtual int attackPower() const;

	/// <summary>
	/// Decreases player health to a minimum of 0 and returns int of how much was decreased.
	/// </summary>
	/// <param name="amount"></param>
	/// <returns></returns>
	virtual int takeDamage(int amount);

	/// <summary>
	/// Increases player health to a maximum of maxHealth and returns int of how much was increased.
	/// </summary>
	/// <param name="amount"></param>
	/// <returns></returns>
	virtual int heal(int amount);
	int maxHealth() const { return maxHealth_; }

	// Inventory (character owns its items)

	/// <summary>
	/// Transfer ownership of item to the player.
	/// Stores in items_.
	/// </summary>
	/// <param name="item"></param>
	void addItem(std::unique_ptr<Item> item);

	/// <summary>
	/// Transfer ownership of item to the caller.
	/// Removes from items_.
	/// </summary>
	/// <param name="item"></param>
	std::unique_ptr<Item> removeItem(const std::string& id);

	/// <summary>
	/// Returns reference to an item owned by the player, or optionally in the scene.
	/// Returns nullptr if not found.
	/// </summary>
	/// <param name="id"></param>
	/// <returns></returns>
	[[nodiscard]] Item* findItem(const std::string& id, bool inScene = false) const;

	/// <summary>
	/// Transfer ownership of entire inventory to the caller.
	/// Removes from items_.
	/// </summary>
	/// <param name="item"></param>
	[[nodiscard]] const std::vector<std::unique_ptr<Item>>& inventory() const 
	{ 
		return inventory_; 
	}

	// Location (non-owning; the Level owns scenes)
	[[nodiscard]] Scene* location() const 
	{ 
		return location_; 
	}

	void setLocation(Scene* s) 
	{ 
		location_ = s; 
	}

	// Subclasses define how they react when another character interacts with them
	virtual std::string interact(Character& other) = 0;

	virtual std::string inventoryList() const;

	void revive() { health_ = maxHealth_; }

protected:
	int maxHealth_, health_;
	Scene* location_ = nullptr;
	std::vector<std::unique_ptr<Item>> inventory_;
	std::mt19937 randGen_; // RNG for fights and dialogue

	int randInt(const int lBound, const int uBound);
	virtual int randDmg();
};

#endif //ZORK_CHARACTER_HPP
