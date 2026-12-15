#pragma once

#include <string>

#include "EnumParser.hpp"

/// <summary>
/// Single word commands. Can be entered during any point in the game.
/// </summary>
enum class Command
{
    None,
    Help,
    Quit,
    Restart,
    Map,
    Inventory,
    Location,
};

/// <summary>
/// Convert string to Command enum
/// </summary>
template <>
struct EnumTraits<Command>
{
    static const auto& mapping()
    {
        static const std::unordered_map<std::string_view, Command> map
        {
            { "help",      Command::Help      },
            { "quit",      Command::Quit      },
            { "restart",   Command::Restart   },
            { "map",       Command::Map       },
            { "inventory", Command::Inventory },
            { "location",  Command::Location  }
        };

        return map;
    }
};

std::string toString(Command cmd);

struct CommandInput
{
    Command command;
};