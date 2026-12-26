#pragma once

#include "money.hpp"

#include <string_view>

namespace monopoly
{

class Game;

enum class Effect
{
    Bonus,
    Fine,
    Start,
    Jail,
    BackThree,
    ForwardThree,
    NextStation,
    Arbat
};

struct EventCard
{
    std::string_view text;
    Effect effect;
    Money amount{ 0 };

    void Apply(Game& game) const;
};

} // namespace monopoly
