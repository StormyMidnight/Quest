#pragma once

#include "Action.hpp"
#include <string>

enum class InputErrorType
{
	EmptyInput,
	UnknownAction,
	MissingContext
};

struct InputError
{
	InputErrorType errType;
	std::string errMessage;
	std::string verb;
	std::string noun;
	ActionableType expected = ActionableType::None;
};