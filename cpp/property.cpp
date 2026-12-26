#include "property.hpp"

#include "bank.hpp"
#include "property_group.hpp"

#include <array>

namespace monopoly
{

Property::Property(std::string_view name, Money price, const PropertyGroup& group)
    : BaseProperty{ name, price }
    , m_group{ group }
{
}

Money Property::GetBaseRent() const
{
    return Money{ Quote().Value() / 10 };
}

Money Property::Rent() const
{
    if (IsAvailable() || IsMortgaged())
    {
        return Money{ 0 };
    }

    // Двойная аренда за монополию действует только до первой постройки
    static constexpr std::array<int, MAX_LEVEL + 1> MULTIPLIERS{ 1, 3, 5, 8, 12, 16 };
    const int factor = m_level == 0 && m_group.IsComplete(*GetOwner()) ? 2 : MULTIPLIERS[m_level];
    return Money{ GetBaseRent().Value() * factor };
}

bool Property::CanMortgage() const
{
    return m_level == 0 && BaseProperty::CanMortgage();
}

bool Property::Build(Player& player, const Bank& bank)
{
    if (GetOwner() != &player || !m_group.CanBuild(*this) || !bank.Collect(player, m_group.GetBuildCost()))
    {
        return false;
    }
    ++m_level;
    return true;
}

bool Property::SellLevel(Player& player, const Bank& bank)
{
    if (GetOwner() != &player || !m_group.CanSell(*this))
    {
        return false;
    }
    bank.Pay(player, m_group.GetBuildCost());
    --m_level;
    return true;
}

void Property::ReturnToBank()
{
    BaseProperty::ReturnToBank();
    m_level = 0;
}

} // namespace monopoly
