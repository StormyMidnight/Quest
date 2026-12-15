#pragma once

#include <string>

#include "EnumParser.hpp"

enum class Decision
{
	None,
	Yes,
	No
};

/// <summary>
/// Convert string to Choice enum
/// </summary>
template <>
struct EnumTraits<Decision>
{
	static const auto& mapping()
	{
		static const std::unordered_map<std::string_view, Decision> map
		{
			 { "yes", Decision::Yes },
			 { "no",  Decision::No  }
		};

		return map;
	}
};

std::string toString(Decision d);