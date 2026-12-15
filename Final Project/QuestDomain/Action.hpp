#pragma once

#include <string>
#include <vector>

#include "EnumParser.hpp"

/// <summary>
/// Player actions. May require follow-up context, called 'actionables'.
/// </summary>
enum class ActionVerb {
	None,
	Go,
	Travel,
	Take,
	Drop,
	Inspect,
	Search,
	Use,
	Open,
	Close,
	Talk,
	Attack,
	Flee
};

/// <summary>
/// Convert string to ActionVerb enum
/// </summary>
template <>
struct EnumTraits<ActionVerb>
{
	static const auto& mapping()
	{
		static const std::unordered_map<std::string_view, ActionVerb> map
		{
			{ "go",      ActionVerb::Go       },
			{ "travel",  ActionVerb::Travel   },
			{ "take",    ActionVerb::Take     },
			{ "drop",    ActionVerb::Drop     },
			{ "inspect", ActionVerb::Inspect  },
			{ "search",  ActionVerb::Search   },
			{ "use",     ActionVerb::Use      },
			{ "open",    ActionVerb::Open     },
			{ "close",   ActionVerb::Close    },
			{ "talk",    ActionVerb::Talk     },
			{ "attack",  ActionVerb::Attack   },
			{ "flee",    ActionVerb::Flee     }
		};

		return map;
	}
};

std::string toString(ActionVerb actVerb);

/// <summary>
/// Context for the ActionVerb.
/// </summary>
enum class ActionableType {
	None,
	Direction,
	Level,
	Item,
	Character,
	Location
};

enum class ActionContext {
	Required,
	NotRequired,
	Optional
};

struct Actionable
{
	ActionableType actType;
	std::string actionable;
};

struct ActionInput
{
	ActionVerb actVerb;
	Actionable actionable;
};