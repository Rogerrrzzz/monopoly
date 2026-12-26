#include "property_action.hpp"

#include "console.hpp"

#include <iostream>

namespace monopoly
{

namespace
{

template <typename... Handlers>
struct ActionVisitor : Handlers...
{
    using Handlers::operator()...;
};

} // namespace

void PrintAction(const PropertyAction& action)
{
    std::visit(ActionVisitor{
        [](const Purchase& purchase)
        {
            std::cout << "[Покупка] Игрок " << console::PlayerNumber(purchase.playerId)
                      << ", " << purchase.propertyName
                      << ", цена " << purchase.price << std::endl;
        },
        [](const RentPayment& payment)
        {
            std::cout << "[Аренда] Игрок " << console::PlayerNumber(payment.payerId)
                      << " заплатил игроку " << console::PlayerNumber(payment.ownerId)
                      << ": " << payment.amount << std::endl;
        },
        [](const Mortgage& mortgage)
        {
            std::cout << "[Залог] Игрок " << console::PlayerNumber(mortgage.playerId)
                      << ", " << mortgage.propertyName
                      << ", выплата банка " << mortgage.payout << std::endl;
        },
    }, action);
}

} // namespace monopoly
