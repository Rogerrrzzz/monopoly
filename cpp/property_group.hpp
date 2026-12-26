#pragma once

#include "money.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace monopoly
{

class Player;
class Property;

class PropertyGroup
{
private:
    std::string m_colour;
    Money m_buildCost;
    std::vector<const Property*> m_properties;

public:
    PropertyGroup(std::string_view colour, Money buildCost);

    [[nodiscard]] const std::string& GetColour() const { return m_colour; }
    [[nodiscard]] Money GetBuildCost() const { return m_buildCost; }

    // Группа ссылается на участки, которые созданы на поле
    void Add(const Property& property);
    [[nodiscard]] bool IsComplete(const Player& player) const;
    [[nodiscard]] bool HasMortgage() const;
    [[nodiscard]] bool CanBuild(const Property& property) const;
    [[nodiscard]] bool CanSell(const Property& property) const;
};

} // namespace monopoly
