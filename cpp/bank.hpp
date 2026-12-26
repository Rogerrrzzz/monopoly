#pragma once

#include "money.hpp"

namespace monopoly
{

class Player;

// Банк не ограничен собственным балансом
class Bank
{
private:
    Money m_jailFine{ 50 };

public:
    static constexpr int BONUS_ROUNDS = 10;

    [[nodiscard]] static Money GetStartBonus(int round);
    [[nodiscard]] Money GetJailFine() const { return m_jailFine; }

    [[nodiscard]] bool Collect(Player& player, Money sum) const;
    void Pay(Player& player, Money sum) const;
    void PayStartBonus(Player& player, int round) const;
    [[nodiscard]] bool CollectJailFine(Player& player) const;
};

} // namespace monopoly
