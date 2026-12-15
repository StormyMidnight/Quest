//
// Created by marle on 10/13/2026.
//
#pragma once
#ifndef ZORK_SCENE_HPP
#define ZORK_SCENE_HPP

#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "GameObject.hpp"
#include "Item.hpp"
#include "Direction.hpp"

class Character;

// A location
class Scene : public GameObject {
public:
	using GameObject::GameObject;

	/// <summary>
	/// Returns a description of the Scene:
	///		If dark or not,
	///		Items, 
	///		Characters, 
	///		Exits
	/// </summary>
	std::string describe() const override;

	/// <summary>
	/// Update a scene description dynamically.
	/// </summary>
	/// <param name="desc"></param>
	void setDescription(const std::string& desc);

	/// <summary>
	/// Creates an exit and maps it to the connected target scene. (Only used by Level)
	/// </summary>
	void setExit(Direction d, Scene* target);

	/// <summary>
	/// Retrieves connected scene from map of exits. Returns nullptr if not found.
	/// </summary>
	Scene* exit(Direction d) const;

	Scene* findExit(const Scene* e) const;

	/// <summary>
	/// Gives Scene ownership of the Item object.
	/// </summary>
	void addItem(std::unique_ptr<Item> item) { items_.push_back(std::move(item)); }

	/// <summary>
	/// Removes ownership of Item from Scene. Returns nullptr if not found.
	/// </summary>
	std::unique_ptr<Item> removeItem(const std::string& id);

	/// <summary>
	/// Retrieves Item from Scene. Returns nullptr if not found.
	/// </summary>
	Item* findItem(const std::string& id) const;

	/// <summary>
	/// Adds Character to list of characters. (Only used by Level)
	/// </summary>
	void addCharacter(Character* c) { characters_.push_back(c); }

	/// <summary>
	/// Erases Character from list of characters. (Only used by Level)
	/// </summary>
	void removeCharacter(Character* c);

	/// <summary>
	/// Retrieves Character from Scene. Returns nullptr if not found.
	/// </summary>
	Character* findCharacter(const std::string& id) const;

	/// <summary>
	/// Returns list of characters. (Only used by Level)
	/// </summary>
	const std::vector<Character*>& characters() const { return characters_; }

	/// <summary>
	/// Returns flag indicating if Scene is dark or not.
	/// </summary>
	bool isDark() const;

	/// <summary>
	/// Returns whether the Scene is dark regardless of any light source present.
	/// </summary>
	bool darkByDefault() const { return dark_; }

	/// <summary>
	/// Read-only view of exits and items (used by the Oracle).
	/// </summary>
	const std::map<Direction, Scene*>& exits() const { return exits_; }
	const std::vector<std::unique_ptr<Item>>& items() const { return items_; }

	/// <summary>
	/// Sets Scene flag to dark or not.
	/// </summary>
	void setDark(bool d) { dark_ = d; }

private:
	std::map<Direction, Scene*> exits_;
	std::vector<std::unique_ptr<Item>> items_;
	std::vector<Character*> characters_;
	bool dark_ = false;
	bool illuminated_ = false;
};

#endif //ZORK_SCENE_HPP
