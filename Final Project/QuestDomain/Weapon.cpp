#include "Weapon.hpp"

std::string Weapon::use(Character&) 
{ 
	return "You brandish the " + name_ + "."; 
}

std::string Weapon::describe() const
{
	return description_ + "\n\nDamage: " + std::to_string(damage_);
}