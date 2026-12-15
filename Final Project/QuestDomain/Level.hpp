//
// Created by marle on 10/13/2026.
//
#pragma once
#ifndef ZORK_LEVEL_HPP
#define ZORK_LEVEL_HPP

#include <map>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>

#include "Character.hpp"
#include "Scene.hpp"

// Owns every Scene and every non-player Character in a region of the game.
class Level : public GameObject {
public:
	using GameObject::GameObject;

	/// <summary>
	/// Gives Level ownership of the Scene object. Returns raw pointer.
	/// </summary>
	Scene* addScene(std::unique_ptr<Scene> scene);

	/// <summary>
	/// Attempts to retrieve a scene from the dictionary by scene id. Returns nullptr if not found.
	/// </summary>
	[[nodiscard]] Scene* scene(const std::string& id) const;

	/// <summary>
	/// Creates a connection between two scenes called an "exit".
	/// Connection can be one or two-way from reference scene.
	/// For two-way connections two exits are created - one in the reference room by Direction dir, 
	/// ...and one in the connected room by Direction opposite of dir.
	/// </summary>
	void connect(const std::string& fromId, Direction dir, const std::string& toId, bool twoWay = true);

	/// <summary>
	/// Gives ownership of the passed Scene object to Level. Returns raw pointer for outside use.
	/// </summary>
	Character* addCharacter(std::unique_ptr<Character> c, const std::string& sceneId);

	/// <summary>
	/// Attempts to retrieve a character from the dictionary by character id. Returns nullptr if not found.
	/// </summary>
	[[nodiscard]] Character* character(const std::string& id) const;

	/// <summary>
	/// Sets starting scene by scene id.
	/// </summary>
	/// <param name="sceneId"></param>
	void setStart(const std::string& sceneId) { startId_ = sceneId; }

	/// <summary>
	/// Attempts to get scene by scene id. Returns nullptr if not found.
	/// </summary>
	[[nodiscard]] Scene* start() const { return scene(startId_); }

	/// <summary>
	/// Read-only view of every scene in the level (used by the Oracle).
	/// </summary>
	[[nodiscard]] const std::map<std::string, std::unique_ptr<Scene>>& scenes() const { return scenes_; }

	/// <summary>
	/// Relocate character from one scene to another by id.
	/// </summary>
	void relocateCharacter(const std::string& cId, const std::string& toId) const;

private:
	std::map<std::string, std::unique_ptr<Scene>> scenes_;
	std::map<std::string, std::unique_ptr<Character>> characters_;
	std::string startId_;
};


#endif //ZORK_LEVEL_HPP
