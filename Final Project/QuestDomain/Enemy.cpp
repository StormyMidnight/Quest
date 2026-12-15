#include "Enemy.hpp"

std::string Enemy::interact(Character&) 
{ 
	return getRandLine();
}

std::string Enemy::takeTurn(Character& target)
{
	int dealt = target.takeDamage(randDmg());

	return dealt > 0 ?
		"You take " + std::to_string(dealt) + " damage."
		:
		"Miss!";
}

std::string Enemy::getRandLine()
{
	if (lines_.empty()) { return ""; }

	std::uniform_int_distribution<> dist(0, lines_.size() - 1);
	return lines_.at(dist(randGen_));
}

std::string Enemy::inventoryList() const
{
	if (inventory_.empty())
	{
		return "The " + name() + " has nothing.";
	}

	std::string s = "You search the " + name() + " and find";

	for (const auto& i : inventory_)
	{
		s += "\n - " + i->name();
	}

	return s;
}