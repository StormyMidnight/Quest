//
// Created by marle on 10/13/2026.
//

#include "Scene.hpp"
#include "Character.hpp"

#include "Enemy.hpp"
#include "TownsFolk.hpp"

#include "Container.hpp"

std::string Scene::describe() const 
{
	if (isDark())
	{
		return "\n\nIt is pitch black. You are likely to be eaten by a grue.";
	}

	std::string s = "\n\n" + name_ + "\n\n" + description_;

	if (!items_.empty())
	{
		s += "\n\nYou see:";
		for (auto& i : items_)
		{
			const auto* container = dynamic_cast<Container*>(i.get());

			s += container && container->isEmpty()
				? "\n   -" + i->name() + " (Empty)"
				: "\n   -" + i->name();
		}
	}

	std::string townsfolk_header = "Townsfolk:";
	std::string townsfolk_list;

	std::string enemies_header = "Enemies:";
	std::string enemies_list;

	for (auto* c : characters_)
	{
		const auto* e = dynamic_cast<Enemy*>(c);
		const auto* t = dynamic_cast<Townsfolk*>(c);

		if (c->id() != "player") {
			if (t) 
			{ 
				townsfolk_list += t->isAlive()
					? "\n   -" + t->name()
					: "\n   -" + t->name() + " (Dead)";
			}
			if (e) 
			{ 
				enemies_list += e->isAlive()
					? "\n   -" + e->name()
					: "\n   -" + e->name() + " (Dead)";
			}
		}
	}

	s = townsfolk_list != ""
		? s + "\n\n" + townsfolk_header + townsfolk_list
		: s;

	s = enemies_list != ""
		? s + "\n\n" + enemies_header + enemies_list
		: s;

	if (!exits_.empty()) 
	{
		s+= "\n\nExits:";
		for (const auto& [d, e] : exits_)
		{
			s += "\n   -" + 
				 toString(d) + ": " + e->name();
		}
	}
	return s;
}

void Scene::setDescription(const std::string& desc)
{
	description_ = std::move(desc);
}

bool Scene::isDark() const
{
	if (!dark_)
	{
		return false;
	}

	bool ill = false;
	for (Character* c : characters_)
	{
		ill = c->hasLight();
		if (ill) { break; }
	}

	return dark_ && !ill;
}

Scene* Scene::exit(Direction d) const 
{
	auto it = exits_.find(d);

	return it == exits_.end() 
		? nullptr 
		: it->second;
}

void Scene::setExit(Direction d, Scene* target) 
{ 
	exits_[d] = target;
	//exit_settings_[d] = { true, true };
}

Scene* Scene::findExit(const Scene* exit) const
{
	for (const auto& [_, e] : exits_)
	{
		if (e->id() == exit->id())
		{
			return e;
		}
	}

	return nullptr;
}

Item* Scene::findItem(const std::string& id) const
{
	for (const auto& item : items_)
	{
		if (item->id() == id)
		{
			return item.get();
		}
	}

	for (const auto& item : items_)
	{
		auto* container =
			dynamic_cast<Container*>(item.get());

		if (!container || !container->isOpen())
		{
			continue;
		}

		for (const auto& contained : container->contents())
		{
			if (contained && contained->id() == id)
			{
				return contained.get();
			}
		}
	}

	return nullptr;
}

std::unique_ptr<Item> Scene::removeItem(const std::string& id)
{
	for (auto it = items_.begin(); it != items_.end(); ++it)
	{
		if ((*it)->id() == id)
		{
			auto result = std::move(*it);
			items_.erase(it);
			return result;
		}
	}

	for (auto& item : items_)
	{
		auto* container =
			dynamic_cast<Container*>(item.get());

		if (!container || !container->isOpen())
		{
			continue;
		}

		if (auto result = container->take(id))
		{
			return result;
		}
	}

	return nullptr;
}

void Scene::removeCharacter(Character* c) 
{
	characters_.erase(
		std::remove(characters_.begin(), 
			characters_.end(), c), characters_.end());
}

Character* Scene::findCharacter(const std::string& id) const
{
	for (const auto& c : characters_)
	{
		if (c->id() == id)
		{
			return c;
		}
	}
	return nullptr;
}