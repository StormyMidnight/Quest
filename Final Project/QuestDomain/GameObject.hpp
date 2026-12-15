//
// Created by marle on 10/12/2026.
//

#ifndef ZORK_GAMEOBJECT_HPP
#define ZORK_GAMEOBJECT_HPP

#pragma once
#include <string>

/// <summary>
/// Root of the hierarchy: everything in the world has an id, name, description.
/// </summary>
class GameObject {
public:
	GameObject(
		std::string id, 
		std::string name, 
		std::string description) 
		: 
		id_(std::move(id)), 
		name_(std::move(name)), 
		description_(std::move(description)) {}

	virtual ~GameObject() = default;

	/// <summary>
	/// Returns identifier for GameObject used for retrieval. Must be unique.
	/// </summary>
	const std::string& id() const { return id_; }

	/// <summary>
	/// Returns name of GameObject used for display.
	/// </summary>
	const std::string& name() const { return name_; }

	/// <summary>
	/// Returns description of GameObject used for display.
	/// </summary>
	virtual std::string describe() const { return description_; }

	/// <summary>
	/// Returns description of GameObject used for display.
	/// </summary>
	virtual std::string examine() const { return description_; }

protected:
	std::string id_, name_, description_;
};

#endif //ZORK_GAMEOBJECT_HPP
