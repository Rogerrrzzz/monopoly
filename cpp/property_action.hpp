#pragma once

#include "money.hpp"

#include <string>
#include <variant>

namespace monopoly
{

struct Purchase
{
    int playerId;
    std::string propertyName;
    Money price;
};

struct RentPayment
{
    int payerId;
    int ownerId;
    Money amount;
};

struct Mortgage
{
    int playerId;
    std::string propertyName;
    Money payout;
};

using PropertyAction = std::variant<Purchase, RentPayment, Mortgage>;

void PrintAction(const PropertyAction& action);

} // namespace monopoly
