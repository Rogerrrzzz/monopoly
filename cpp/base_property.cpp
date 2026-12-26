#include "base_property.hpp"

#include "bank.hpp"
#include "game.hpp"
#include "player.hpp"

namespace monopoly
{

BaseProperty::BaseProperty(std::string_view name, Money price)
    : BaseCell{ name }
    , m_price{ price }
{
}

void BaseProperty::OnLand(Game& game)
{
    game.VisitProperty(*this);
}

Money BaseProperty::GetMortgageValue() const
{
    return Money{ m_price.Value() / 2 };
}

Money BaseProperty::GetRedeemCost() const
{
    return Money{ GetMortgageValue().Value() * 110 / 100 };
}

bool BaseProperty::Buy(Player& buyer, const Bank& bank)
{
    if (!IsAvailable() || !bank.Collect(buyer, m_price))
    {
        return false;
    }
    m_owner = &buyer;
    return true;
}

bool BaseProperty::CanMortgage() const
{
    return m_owner && !m_mortgaged;
}

bool BaseProperty::Mortgage(Player& player, const Bank& bank)
{
    if (m_owner != &player || !CanMortgage())
    {
        return false;
    }
    bank.Pay(player, GetMortgageValue());
    m_mortgaged = true;
    return true;
}

bool BaseProperty::Redeem(Player& player, const Bank& bank)
{
    if (m_owner != &player || !m_mortgaged || !bank.Collect(player, GetRedeemCost()))
    {
        return false;
    }
    m_mortgaged = false;
    return true;
}

void BaseProperty::ReturnToBank()
{
    m_owner = nullptr;
    m_mortgaged = false;
}

} // namespace monopoly
