//
// Created by marle on 10/12/2026.
//

#include "Character.hpp"
#include "Scene.hpp"

int Character::attackPower() const 
{
	int best = 1;
	for (const auto& i : inventory_)
	{
		if (auto* w = dynamic_cast<Weapon*>(i.get()))
		{
			best = std::max(best, w->damage());
		}
	}
	return best;
}

bool Character::hasLight() const
{
	for (const auto& item : inventory_)
	{
		if (auto* light = dynamic_cast<LightSource*>(item.get()))
		{
			if (light->isLit())
			{
				return true;
			}
		}
	}

	return false;
}

int Character::takeDamage(int amount) 
{
	if (amount <= 0 || health_ <= 0)
	{
		return 0;
	}

	int dealt = std::min(amount, health_);
	health_ -= dealt;
	return dealt;
}

int Character::heal(int amount) 
{
	if (amount <= 0)
	{
		return 0;
	}

	int prevHealth = health_;

	health_ = std::min(maxHealth_, health_ + amount);
	return health_ - prevHealth;
}

void Character::addItem(std::unique_ptr<Item> item) 
{ 
	inventory_.push_back(std::move(item)); 
}

Item* Character::findItem(const std::string& id, bool inScene) const
{
	// Search character inventory.
	for (const auto& item : inventory_)
	{
		if (item && item->id() == id)
		{
			return item.get();
		}
	}

	// Optionally search current scene.
	if (inScene && location_)
	{
		return location_->findItem(id);
	}

	return nullptr;
}

std::unique_ptr<Item> Character::removeItem(const std::string& id)
{
	for (auto it = inventory_.begin(); it != inventory_.end(); ++it) 
	{
		if ((*it)->id() == id)
		{
			auto out = std::move(*it);
			inventory_.erase(it);
			return out;
		}
	}
	return nullptr;
}

int Character::randInt(const int lBound, const int uBound)
{
	std::uniform_int_distribution<> dist(lBound, uBound);
	return dist(randGen_);
}

int Character::randDmg()
{
	return randInt(0, attackPower());
}

std::string Character::inventoryList() const
{
	if (inventory_.empty())
	{
		return "You are empty-handed.";
	}

	std::string s = "You are carrying:";

	for (const auto& i : inventory_)
	{
		s += "\n - " + i->name();
	}

	return s;
}