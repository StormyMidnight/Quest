//
// Created by marle on 10/13/2026.
//

#include "Level.hpp"

#pragma region Scene Functions
Scene* Level::scene(const std::string& id) const 
{
	auto it = scenes_.find(id);

	return it == scenes_.end() 
		? nullptr 
		: it->second.get();
}

void Level::connect(const std::string& fromId, Direction dir, const std::string& toId, bool twoWay) 
{
	Scene* a = scene(fromId);
	Scene* b = scene(toId);

	if (!a || !b) { return; }

	a->setExit(dir, b);
	if (twoWay)
	{
		b->setExit(opposite(dir), a);
	}
}

Scene* Level::addScene(std::unique_ptr<Scene> scene) 
{
	if (!scene)
	{
		throw std::invalid_argument("Cannot add a null scene.");
	}

	auto it = scenes_.find(scene->id());
	if (it != scenes_.end())
	{
		throw std::invalid_argument("Cannot replace existing scene.");
	}

	Scene* raw = scene.get();
	scenes_[scene->id()] = std::move(scene);
	return raw;
}
#pragma endregion

#pragma region Character Functions
Character* Level::character(const std::string& id) const
{
	auto it = characters_.find(id);

	if (it == characters_.end())
	{
		return nullptr;
	}

	return it->second.get();
}

Character* Level::addCharacter(std::unique_ptr<Character> c, const std::string& sceneId)
{
	if (!c)
	{
		throw std::invalid_argument("Cannot add a null character.");
	}

	auto it = characters_.find(c->id());
	if (it != characters_.end())
	{
		throw std::invalid_argument("Cannot replace existing character.");
	}

	Character* raw = c.get();
	if (Scene* s = scene(sceneId))
	{
		s->addCharacter(raw); raw->setLocation(s);
	}

	characters_[c->id()] = std::move(c);
	return raw;
}

void Level::relocateCharacter(const std::string& cId, const std::string& toId) const
{
	Character* c = character(cId);
	Scene* toScene = scene(toId);

	if (!c || !toScene)
	{
		return;
	}

	Scene* fromScene = c->location();

	if (fromScene == toScene)
	{
		return;
	}

	if (fromScene != nullptr)
	{
		fromScene->removeCharacter(c);
	}

	toScene->addCharacter(c);
	c->setLocation(toScene);
}
#pragma endregion