#pragma once

#include "base_property.hpp"

namespace monopoly
{

class PropertyGroup;

class Property final : public BaseProperty
{
private:
    const PropertyGroup& m_group;
    int m_level{ 0 };

public:
    static constexpr int MAX_LEVEL = 5;

    Property(std::string_view name, Money price, const PropertyGroup& group);
    [[nodiscard]] const PropertyGroup& GetGroup() const { return m_group; }
    [[nodiscard]] int GetLevel() const { return m_level; }
    [[nodiscard]] Money GetBaseRent() const;
    [[nodiscard]] Money Rent() const override;
    [[nodiscard]] bool CanMortgage() const override;
    [[nodiscard]] bool Build(Player& player, const Bank& bank);
    [[nodiscard]] bool SellLevel(Player& player, const Bank& bank);
    void ReturnToBank() override;
};

} // namespace monopoly
