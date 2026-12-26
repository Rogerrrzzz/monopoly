#include "player.hpp"

#include "dice.hpp"
#include "game_rule_error.hpp"

namespace monopoly
{

Player::Player(int id, std::string_view name)
    : m_id{ id }
    , m_name{ name }
{
}

bool Player::CanPay(Money sum) const
{
    return !m_bankrupt && sum >= Money{ 0 } && m_balance >= sum;
}

bool Player::Pay(Money sum)
{
    if (!CanPay(sum))
    {
        return false;
    }
    m_balance += Money{ -sum.Value() };
    return true;
}

void Player::Receive(Money sum)
{
    if (sum < Money{ 0 })
    {
        throw GameRuleError{ "Сумма выплаты не может быть отрицательной" };
    }
    m_balance += sum;
}

bool Player::PayRent(Player& owner, Money sum)
{
    if (&owner == this || !Pay(sum))
    {
        return false;
    }
    owner.Receive(sum);
    return true;
}

void Player::GoToJail()
{
    m_inJail = true;
    m_failedAttempts = 0;
}

bool Player::TryRelease(const Dice& dice)
{
    if (!m_inJail || m_failedAttempts >= MAX_ATTEMPTS)
    {
        return false;
    }
    if (dice.IsDouble())
    {
        Release();
        return true;
    }
    ++m_failedAttempts;
    return false;
}

void Player::Release()
{
    m_inJail = false;
    m_failedAttempts = 0;
}

void Player::DeclareBankruptcy()
{
    m_bankrupt = true;
    m_balance = Money{ 0 };
    Release();
}

} // namespace monopoly
