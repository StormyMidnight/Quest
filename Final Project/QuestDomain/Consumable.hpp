#pragma once

#include "Item.hpp"

// Consumables are one-time use items that cause some effect after being consumed.
class Consumable : public Item {
public:
	Consumable(
		std::string id, 
		std::string name, 
		std::string desc, 
		int healAmount)
		: Item(
			std::move(id), 
			std::move(name), 
			std::move(desc)), 
		heal_(healAmount) 
	{ maxHeal_ = heal_; }

	/// <summary>
	/// Using a consumable applies effects and sets consumed_ to true. Does nothing if already consumed.
	/// </summary>
	std::string use(Character& user) override;

	/// <summary>
	/// Flag indicating if is consumed or not.
	/// </summary>
	bool consumed() const 
	{
		return consumed_; 
	}

	/// <summary>
	/// Amount healed when consumed.
	/// </summary>
	int healAmount() const
	{
		return heal_;
	}

private:
	int maxHeal_;
	int heal_;
	bool consumed_ = false;
};