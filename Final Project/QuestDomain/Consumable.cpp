#include "Consumable.hpp"
#include "Character.hpp"

std::string Consumable::use(Character& user)
{
    if (consumed_)
    {
        return "It's gone.";
    }

    int amountHealed = user.heal(heal_);

    if (amountHealed == 0)
    {
        return "You are already at max health.";
    }

    heal_ -= amountHealed;

    std::string message =
        "You use the " + name_ +
        " and recover " +
        std::to_string(amountHealed) +
        " health.";

    if (heal_ == 0)
    {
        consumed_ = true;
        return message;
    }

    return message +
        "\n\nThere is " +
        std::to_string(heal_) +
        " remaining.";
}