#include "game.hpp"

#include "console.hpp"
#include "property.hpp"
#include "property_action.hpp"

#include <algorithm>
#include <iostream>

namespace monopoly
{

void Game::Manage(Action action)
{
    Player& player = Current();
    auto options = m_board.PropertiesOf(player);
    std::erase_if(options, [action](const BaseProperty* item)
    {
        const auto* street = dynamic_cast<const Property*>(item);
        switch (action)
        {
        case Action::Build:
            return !street || !street->GetGroup().CanBuild(*street);
        case Action::Sell:
            return !street || !street->GetGroup().CanSell(*street);
        case Action::Mortgage:
            return !item->CanMortgage();
        case Action::Redeem:
            return !item->IsMortgaged();
        }
        return true;
    });

    switch (action)
    {
    case Action::Build:
        std::cout << "СТРОИТЕЛЬСТВО   /   Стоимость следующего уровня\n"
                  << "Нужна вся группа без залогов. Строить можно на наименее застроенных участках.\n";
        break;
    case Action::Sell:
        std::cout << "ПРОДАЖА   /   Возврат полной стоимости одного уровня\n"
                  << "Начните с наиболее застроенных участков. После продажи отеля останутся 4 дома.\n";
        break;
    case Action::Mortgage:
        std::cout << "ЗАЛОГ   /   Банк выплатит половину цены\n"
                  << "Сначала продайте все постройки на выбранном участке. Аренда в залоге равна 0.\n";
        break;
    case Action::Redeem:
        std::cout << "ВЫКУП   /   Банк возьмёт 110% суммы залога\n";
        break;
    }

    if (options.empty())
    {
        std::cout << "Нет подходящих объектов.\n";
        return;
    }

    std::cout << "\nБаланс: " << player.GetBalance() << "\n";
    for (std::size_t i = 0; i < options.size(); ++i)
    {
        const BaseProperty& item = *options[i];
        std::cout << '[' << i + 1 << "] " << item.GetName();
        if (action == Action::Build || action == Action::Sell)
        {
            const auto& street = static_cast<const Property&>(item);
            const int level = street.GetLevel();
            const int next = level + (action == Action::Build ? 1 : -1);
            std::cout << "   " << street.GetGroup().GetColour() << "   Ур. " << level << " -> " << next
                      << "   " << street.GetGroup().GetBuildCost();
        }
        else
        {
            std::cout << "   " << (action == Action::Mortgage ? item.GetMortgageValue() : item.GetRedeemCost());
        }
        std::cout << "\n";
    }
    const int choice = console::Choice("Номер объекта или 0 для отмены > ", 0, static_cast<int>(options.size()));
    if (choice == 0)
    {
        return;
    }

    BaseProperty& item = *options[choice - 1];
    if (!console::Confirm("Подтвердить операцию?"))
    {
        return;
    }

    bool success = false;
    switch (action)
    {
    case Action::Build:
        success = static_cast<Property&>(item).Build(player, m_bank);
        break;
    case Action::Sell:
        success = static_cast<Property&>(item).SellLevel(player, m_bank);
        break;
    case Action::Mortgage:
        success = item.Mortgage(player, m_bank);
        if (success)
        {
            PrintAction(Mortgage{ player.GetId(), item.GetName(), item.GetMortgageValue() });
        }
        break;
    case Action::Redeem:
        success = item.Redeem(player, m_bank);
        break;
    }
    if (success)
    {
        std::cout << item.GetName() << ". Аренда: " << item.Rent() << ". Баланс: " << player.GetBalance() << ".\n";
    }
    else
    {
        std::cout << "Недостаточно денег. Операция отменена.\n";
    }
}

bool Game::CoverDebt(Money due)
{
    Player& player = Current();
    while (!player.CanPay(due))
    {
        const auto items = m_board.PropertiesOf(player);
        const bool canSell = std::ranges::any_of(items, [](const BaseProperty* item)
        {
            const auto* street = dynamic_cast<const Property*>(item);
            return street && street->GetGroup().CanSell(*street);
        });
        const bool canMortgage = std::ranges::any_of(items, &BaseProperty::CanMortgage);

        std::cout << "\nК оплате " << due << ". Баланс " << player.GetBalance()
                  << ". Не хватает " << due.Value() - player.GetBalance().Value() << ".\n";
        if (!canSell && !canMortgage)
        {
            Eliminate();
            return false;
        }

        if (canSell && canMortgage)
        {
            const int choice = console::Choice("[1] Продать постройку   [2] Заложить недвижимость > ", 1, 2);
            Manage(choice == 1 ? Action::Sell : Action::Mortgage);
        }
        else
        {
            Manage(canSell ? Action::Sell : Action::Mortgage);
        }
    }
    return true;
}

void Game::Eliminate()
{
    Player& player = Current();
    for (BaseProperty* item : m_board.PropertiesOf(player))
    {
        item->ReturnToBank();
    }
    player.DeclareBankruptcy();
    std::cout << "Игрок " << player.GetName() << " объявлен банкротом. Имущество возвращено банку.\n";
}

} // namespace monopoly
