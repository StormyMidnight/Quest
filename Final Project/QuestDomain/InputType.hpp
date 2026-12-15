#pragma once

#include "EnumParser.hpp"

/// <summary>
/// Defines the types of input that can be processed.
/// </summary>
enum class InputType {
	Command,
	Action,
	Decision,
	Filler
};

/// <summary>
/// Convert string to InputType enum
/// </summary>
template <>
struct EnumTraits<InputType>
{
	static const auto& mapping()
	{
		static const std::unordered_map<std::string_view, InputType> map
		{
			{ "COMMAND",     InputType::Command  },
			{ "ACTION",      InputType::Action   },
			{ "DECISION",    InputType::Decision },
			{ "FILLER",      InputType::Filler   }
		};

		return map;
	}
};