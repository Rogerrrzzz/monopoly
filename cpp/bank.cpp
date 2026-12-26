#include "bank.hpp"

#include "player.hpp"

namespace monopoly
{

bool Bank::Collect(Player& player, Money sum) const
{
    return player.Pay(sum);
}

void Bank::Pay(Player& player, Money sum) const
{
    player.Receive(sum);
}

Money Bank::GetStartBonus(int round)
{
    return Money{ round <= BONUS_ROUNDS ? 100 : 0 };
}

void Bank::PayStartBonus(Player& player, int round) const
{
    Pay(player, GetStartBonus(round));
}

bool Bank::CollectJailFine(Player& player) const
{
    return Collect(player, m_jailFine);
}

} // namespace monopoly
