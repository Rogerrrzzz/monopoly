#include "property_action.hpp"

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
            std::cout << "[Покупка] Игрок " << purchase.playerId << ", " << purchase.propertyName
                      << ", цена " << purchase.price << std::endl;
        },
        [](const RentPayment& payment)
        {
            std::cout << "[Аренда] Игрок " << payment.payerId << " заплатил игроку " << payment.ownerId
                      << ": " << payment.amount << std::endl;
        },
        [](const Mortgage& mortgage)
        {
            std::cout << "[Залог] Игрок " << mortgage.playerId << ", " << mortgage.propertyName
                      << ", выплата банка " << mortgage.payout << std::endl;
        },
    }, action);
}

} // namespace monopoly
