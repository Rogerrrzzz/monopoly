#include "property_group.hpp"

#include "property.hpp"

#include <algorithm>

namespace monopoly
{

PropertyGroup::PropertyGroup(std::string_view colour, Money buildCost)
    : m_colour{ colour }
    , m_buildCost{ buildCost }
{
}

void PropertyGroup::Add(const Property& property)
{
    m_properties.push_back(&property);
}

bool PropertyGroup::IsComplete(const Player& player) const
{
    return m_properties.size() >= 2 && std::ranges::all_of(m_properties, [&player](const Property* item)
    {
        return item->GetOwner() == &player;
    });
}

bool PropertyGroup::HasMortgage() const
{
    return std::ranges::any_of(m_properties, [](const Property* item)
    {
        return item->IsMortgaged();
    });
}

bool PropertyGroup::CanBuild(const Property& property) const
{
    if (!property.GetOwner() || !IsComplete(*property.GetOwner()) || HasMortgage() ||
        property.GetLevel() >= Property::MAX_LEVEL)
    {
        return false;
    }

    // Строить можно на одном из участков с минимальным уровнем
    return std::ranges::all_of(m_properties, [&property](const Property* item)
    {
        return item->GetLevel() >= property.GetLevel();
    });
}

bool PropertyGroup::CanSell(const Property& property) const
{
    // Продаём по одному уровню, начиная с наиболее застроенных участков
    return property.GetLevel() > 0 && std::ranges::all_of(m_properties, [&property](const Property* item)
    {
        return item->GetLevel() <= property.GetLevel();
    });
}

} // namespace monopoly
