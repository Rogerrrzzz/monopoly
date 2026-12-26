#pragma once

#include "base_cell.hpp"
#include "money.hpp"

namespace monopoly
{

class Player;
class Bank;

class BaseProperty : public BaseCell
{
private:
    Money m_price;
    // Игроки живут всю партию, nullptr означает свободный объект у банка
    Player* m_owner{ nullptr };
    bool m_mortgaged{ false };

public:
    BaseProperty(std::string_view name, Money price);

    [[nodiscard]] Money Quote() const { return m_price; }
    [[nodiscard]] Player* GetOwner() const { return m_owner; }
    [[nodiscard]] bool IsAvailable() const { return m_owner == nullptr; }
    [[nodiscard]] bool IsMortgaged() const { return m_mortgaged; }
    [[nodiscard]] Money GetMortgageValue() const;
    [[nodiscard]] Money GetRedeemCost() const;

    void OnLand(Game& game) override;
    [[nodiscard]] virtual Money Rent() const = 0;
    [[nodiscard]] bool Buy(Player& buyer, const Bank& bank);
    [[nodiscard]] virtual bool CanMortgage() const;
    [[nodiscard]] bool Mortgage(Player& player, const Bank& bank);
    [[nodiscard]] bool Redeem(Player& player, const Bank& bank);
    virtual void ReturnToBank();
};

} // namespace monopoly
