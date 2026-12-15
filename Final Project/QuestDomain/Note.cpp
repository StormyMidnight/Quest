#include "Note.hpp"

std::string Note::describe() const
{
	return "It reads... \n\n" + description_;
}