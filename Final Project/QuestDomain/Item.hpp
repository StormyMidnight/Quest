//
// Created by marle on 10/13/2026.
//

#pragma once
#ifndef ZORK_ITEM_HPP
#define ZORK_ITEM_HPP

#include "GameObject.hpp"
#include <memory>
#include <vector>

class Character;

class Item : public GameObject {
public:
	Item(
		std::string id, 
		std::string name, 
		std::string desc, 
		int weight = 1, 
		bool takeable = true,
		bool droppable = true)
		: GameObject(
			std::move(id), 
			std::move(name), 
			std::move(desc)), 
		weight_(weight), 
		takeable_(takeable),
		droppable_(droppable) {}

	/// <summary>
	/// Used for encumberance system (not used).
	/// </summary>
	int weight() const 
	{ 
		return weight_; 
	}

	/// <summary>
	/// Returns flag indicating if Item can be added to inventory.
	/// </summary>
	bool takeable() const 
	{ 
		return takeable_; 
	}

	/// <summary>
	/// Returns flag indicating if Item can be dropped from inventory.
	/// </summary>
	bool droppable() const
	{
		return droppable_;
	}

	/// <summary>
	/// Returns description of Item use.
	/// </summary>
	virtual std::string use(Character& user);

protected:
	int weight_;
	bool takeable_;
	bool droppable_;
};

#endif //ZORK_ITEM_HPP
