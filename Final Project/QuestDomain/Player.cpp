#include "Player.hpp"
#include "Scene.hpp"

std::string Player::move(Direction dir)
{
	if (!location_) 
	{ 
		return "You are nowhere.";
	}

	Scene* next = location_->exit(dir);

	if (!next) 
	{ 
		return "You can't go that way.";
	}

	prevLocation_ = location_;

	location_->removeCharacter(this);
	next->addCharacter(this);
	location_ = next;

	return next->describe();
}

std::string Player::take(const std::string& itemId)
{
	if (!location_)
	{
		return "You are nowhere.";
	}

	if (location_->isDark())
	{
		return "It's too dark to see anything.";
	}

	Item* peek = location_->findItem(itemId);
	if (peek)
	{
		if (!peek->takeable())
		{
			return "You can't take that.";
		}
		
		addItem(location_->removeItem(itemId));
		return "Taken.";
	}

	Item* loot;
	for (auto* c : location_->characters())
	{
		if (Enemy* e = dynamic_cast<Enemy*>(c))
		{
			if (!e->isAlive())
			{
				loot = e->findItem(itemId);

				if (loot)
				{
					if (!loot->takeable())
					{
						return "You can't take that.";
					}

					addItem(e->removeItem(itemId));
					return "Taken.";
				}
			}
		}
	}

	return "You don't see that here.";
}

std::string Player::use(const std::string& itemId)
{
	Item* pull = findItem(itemId, true);

	if (!pull)
	{
		return "You don't have that.";
	}

	return pull->use(*this);
}

std::string Player::drop(const std::string& itemId) 
{
	if (!location_)
	{
		return "You are nowhere.";
	}

	Item* pull = findItem(itemId);

	if (!pull)
	{
		return "You don't have that.";
	}

	if (!pull->droppable())
	{
		return "You can't drop that.";
	}

	auto item = removeItem(itemId);

	location_->addItem(std::move(item));

	return "Dropped.";
}

std::string Player::inspect(const std::string& itemId)
{
	if (!location_)
	{
		return "You are nowhere.";
	}

	if (location_->isDark())
	{
		return "It's too dark to see anything.";
	}

	Item* pull = findItem(itemId);

	if (pull)
	{
		return "You retrieve the " + pull->name() + " from your inventory...\n" + pull->describe();
	}

	Item* peek = location_->findItem(itemId);

	if (peek)
	{
		return "You inspect the " + peek->name() + "...\n" + peek->describe();
	}

	return "You don't see that here or in your inventory.";
}

std::string Player::attack(const std::string& cId)
{
	if (!location_)
	{
		return "You are nowhere.";
	}

	if (location_->isDark())
	{
		return "It's too dark to see anything.";
	}

	auto* c = location_->findCharacter(cId);

	if (!c)
	{
		return "You don't see them here.";
	}

	if (c == this)
	{
		return "Why are you attacking yourself?";
	}

	if (auto* e = dynamic_cast<Enemy*>(c))
	{
		if (e->isAlive())
		{
			int damage = randDmg();
			if (damage == 0) { return "You miss!"; }

			e->takeDamage(damage);

			if (!e->isAlive())
			{
				return "You defeat the " + e->name() + "!";
			}

			return 
				"You attack the " + e->name() + 
				" and deal " + std::to_string(damage) +
				" damage!";
		}

		return "The " + e->name() + " is already dead.";
	}
	else
	{
		return "Attacking innocents is not the hero's way!";
	}
}

bool Player::flee(const std::string& cId, std::string& response)
{
	if (!location_)
	{
		response = "You are nowhere.";
		return false;
	}

	auto* c = location_->findCharacter(cId);

	if (!c)
	{
		response = "Who are you running from?";
		return false;
	}

	if (c == this)
	{
		response = "You can't run from yourself.";
		return false;
	}

	if (auto* e = dynamic_cast<Enemy*>(c))
	{
		if (e->isAlive())
		{
			double chance = randInt(0, 100) / 100.0; 
			double threshold = (1.0*e->health()) / e->maxHealth();

			if (chance < threshold/2) 
			{ 
				response = "Unable to flee from the " + e->name() + "!";
				return false;
			}

			Scene* next = prevLocation_;

			if (!next)
			{
				response = "There is nowhere to retreat!";
				return false;
			}

			Scene* origin = location_;

			origin->removeCharacter(this);
			next->addCharacter(this);

			location_ = next;
			prevLocation_ = origin;

			response = "You fled from the " + e->name() + "!";
			return true;
		}

		response = "The " + e->name() + " is dead.";
		return false;
	}
	else
	{
		response = "Townsfolk are peaceful. No need to flee.";
		return false;
	}

}

std::string Player::inventoryList() const 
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

std::string Player::playerStats() const
{
	if (!isAlive()) { return "You are dead."; }

	return
		"Health: "   + std::to_string(health_) + "/" + std::to_string(maxHealth_) +
		"\nDamage: " + std::to_string(attackPower()) +
		"\nScore: "  + std::to_string(score_);
}