#pragma once

#include "money.hpp"

#include <string>
#include <string_view>

namespace monopoly
{

class Dice;

class Player
{
private:
    int m_id;
    std::string m_name;
    Money m_balance{ 1500 };
    int m_position{ 0 };
    bool m_inJail{ false };
    int m_failedAttempts{ 0 };
    bool m_bankrupt{ false };

public:
    static constexpr int MAX_ATTEMPTS = 3;

    Player(int id, std::string_view name);

    [[nodiscard]] int GetId() const { return m_id; }
    [[nodiscard]] const std::string& GetName() const { return m_name; }
    [[nodiscard]] Money GetBalance() const { return m_balance; }
    [[nodiscard]] int GetPosition() const { return m_position; }
    [[nodiscard]] bool IsInJail() const { return m_inJail; }
    [[nodiscard]] int GetFailedAttempts() const { return m_failedAttempts; }
    [[nodiscard]] bool IsBankrupt() const { return m_bankrupt; }

    void SetPosition(int position) { m_position = position; }
    [[nodiscard]] bool CanPay(Money sum) const;
    [[nodiscard]] bool Pay(Money sum);
    void Receive(Money sum);
    [[nodiscard]] bool PayRent(Player& owner, Money sum);

    void GoToJail();
    [[nodiscard]] bool TryRelease(const Dice& dice);
    void Release();
    void DeclareBankruptcy();
};

} // namespace monopoly
