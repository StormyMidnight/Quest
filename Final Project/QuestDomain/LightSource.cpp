#include "LightSource.hpp"

std::string LightSource::use(Character&) 
{
	lit_ = !lit_;
	return lit_ ? "The " + name_ + " is now on." : "The " + name_ + " is now off.";
}

std::string LightSource::describe() const
{
	std::string isLit = lit_ ? "Yes" : "No";

	return description_ + "\n\nCurrently Lit: " + isLit;
}