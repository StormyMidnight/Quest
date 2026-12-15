#include "TownsFolk.hpp"

std::string Townsfolk::interact(Character&) 
{
	if (dialogue_.empty())
	{
		return name_ + " says nothing.";
	}

	std::string line = dialogue_[next_];

	next_ = (next_ + 1) % dialogue_.size();

	return name_ + " says: \"" + line + "\"";
}