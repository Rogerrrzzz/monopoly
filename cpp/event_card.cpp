#include "event_card.hpp"

#include "game.hpp"

namespace monopoly
{

void EventCard::Apply(Game& game) const
{
    switch (effect)
    {
    case Effect::Bonus:
        game.GiveBonus(amount);
        break;
    case Effect::Fine:
        game.Charge(amount);
        break;
    case Effect::Start:
        game.MoveTo(0);
        break;
    case Effect::Jail:
        game.SendToJail();
        break;
    case Effect::BackThree:
        game.Move(-3);
        break;
    case Effect::ForwardThree:
        game.Move(3);
        break;
    case Effect::NextStation:
        game.MoveToStation();
        break;
    case Effect::Arbat:
        game.MoveTo(Board::ARBAT);
        break;
    }
}

} // namespace monopoly
