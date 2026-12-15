#include "Command.hpp"

std::string toString(Command cmd)
{
    switch (cmd)
    {
    case Command::Help:      return "help";
    case Command::Quit:      return "quit";
    case Command::Restart:   return "restart";
    case Command::Map:       return "map";
    case Command::Inventory: return "inventory";
    case Command::Location:  return "location";
    default:                 return "?";
    }
}
