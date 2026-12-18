#include "base_property.hpp"
#include "double_rent_policy.hpp"
#include "money.hpp"
#include "player.hpp"
#include "property.hpp"
#include "property_action.hpp"
#include "railway_station.hpp"
#include "rent_calculator.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <windows.h>

namespace
{

using PropertyPointer = std::shared_ptr<monopoly::BaseProperty>;

void PrintProperties(std::span<const PropertyPointer> properties)
{
    std::ranges::for_each(properties, [](const PropertyPointer& property)
    {
        std::cout << "  " << *property << std::endl;
    });
}

} // namespace

int main()
{
    SetConsoleOutputCP(1251);
    std::cout << "ЛР 7. Контейнеры, алгоритмы и лямбда-функции" << std::endl;

    std::cout << "\n1. Контейнеры (vector, map, list, span, array)" << std::endl;
    // Участки и вокзалы в std::vector через shared_ptr<BaseProperty>
    const auto street = std::make_shared<monopoly::Property>("Арбат", 200, 20);
    const auto station = std::make_shared<monopoly::RailwayStation>("Рижский вокзал", 200, 25);
    const std::vector<PropertyPointer> board{
        std::make_shared<monopoly::Property>("Тверская", 220, 22),
        street,
        station,
    };

    // Игроки по ID в std::map
    std::map<int, monopoly::Player> players;
    players.try_emplace(1, 1, "Алексей", 600);
    players.try_emplace(2, 2, "Игорь", 350);
    players.try_emplace(3, 3, "Марк", 250);

    // Порядок ходов в std::list
    std::list<int> turnOrder{ 1, 2, 3 };

    std::cout << "Первые две клетки (span):" << std::endl;
    // Передача первых двух клеток через std::span
    PrintProperties(std::span{ board }.first(2));
    turnOrder.splice(turnOrder.end(), turnOrder, turnOrder.begin());
    std::cout << "Таблица множителей аренды (std::array) — расчёт в разделе 6" << std::endl;

    std::cout << "\n2. Алгоритмы" << std::endl;
    // Поиск игрока в очереди по ID и его удаление (find и erase)
    const int leavingPlayerId = 3;
    if (const auto leaving = std::ranges::find(turnOrder, leavingPlayerId); leaving != turnOrder.end())
    {
        std::cout << "Найден в очереди (find): " << players.at(*leaving).GetName() << std::endl;
    }
    std::erase(turnOrder, leavingPlayerId);
    std::cout << "Очередь после хода Алексея и выхода Марка (erase):";
    std::ranges::for_each(turnOrder, [&players](int playerId)
    {
        std::cout << ' ' << players.at(playerId).GetName();
    });
    std::cout << std::endl;

    // Лямбда сравнения цен (min_element, max_element и sort)
    const auto byPrice = [](const PropertyPointer& left, const PropertyPointer& right)
    {
        return left->GetPrice() < right->GetPrice();
    };
    const auto cheapest = std::ranges::min_element(board, byPrice);
    const auto mostExpensive = std::ranges::max_element(board, byPrice);
    std::cout << "Минимальная цена (min_element): " << (*cheapest)->GetName() << " - " << (*cheapest)->GetPrice()
              << std::endl;
    std::cout << "Максимальная цена (max_element): " << (*mostExpensive)->GetName() << " - "
              << (*mostExpensive)->GetPrice() << std::endl;

    // Поиск Арбата по названию (find_if)
    if (const auto found = std::ranges::find_if(board, [](const PropertyPointer& property)
    {
        return property->GetName() == "Арбат";
    }); found != board.end())
    {
        std::cout << "Найден по названию (find_if): " << **found << std::endl;
    }

    // Копирование указателей и сортировка по цене (copy и sort)
    std::vector<PropertyPointer> sortedProperties;
    std::ranges::copy(board, std::back_inserter(sortedProperties));
    std::ranges::sort(sortedProperties, byPrice);
    std::cout << "Копия списка по возрастанию цены (copy, sort):" << std::endl;
    PrintProperties(sortedProperties);

    // Захват лимита по значению [limit] и по ссылке [&limit]
    int limit = 210;
    const auto fitsSavedLimit = [limit](const PropertyPointer& property)
    {
        return !property->IsOwned() && property->GetPrice() <= limit;
    };
    const auto fitsCurrentLimit = [&limit](const PropertyPointer& property)
    {
        return !property->IsOwned() && property->GetPrice() <= limit;
    };

    // Отбор свободной недвижимости по цене и проверка наличия предложений (copy_if и any_of)
    std::vector<PropertyPointer> offers;
    std::ranges::copy_if(board, std::back_inserter(offers), fitsSavedLimit);
    std::cout << "Свободные объекты по цене до " << limit << " (copy_if):" << std::endl;
    PrintProperties(offers);
    std::cout << std::boolalpha << "Есть хотя бы одно предложение (any_of): "
              << std::ranges::any_of(board, fitsSavedLimit) << std::endl;

    // Сохраняем результаты захватов до покупки Арбата
    limit = 230;
    const auto offersAtSavedLimit = std::ranges::count_if(board, fitsSavedLimit);
    const auto offersAtCurrentLimit = std::ranges::count_if(board, fitsCurrentLimit);

    auto& owner = players.at(1);
    owner.BuyProperty(street);
    // Удаление купленного участка из предложений (erase_if)
    std::erase_if(offers, [](const PropertyPointer& property) { return property->IsOwned(); });
    std::cout << "Предложения после покупки Арбата (erase_if): " << offers.size() << std::endl;

    // Получение названий свободных клеток (views::filter и views::transform)
    auto freeNames = board
        | std::views::filter([](const PropertyPointer& property) { return !property->IsOwned(); })
        | std::views::transform([](const PropertyPointer& property) { return property->GetName(); });
    std::cout << "Свободные клетки после покупки (views::filter, views::transform):" << std::endl;
    std::ranges::for_each(freeNames, [](std::string_view name)
    {
        std::cout << "  " << name << std::endl;
    });

    // Обработка покупки, аренды и залога через std::variant и std::visit (property_action.cpp)
    std::cout << "\n3. std::variant и std::visit" << std::endl;
    monopoly::PrintAction(monopoly::Purchase{
        owner.GetId(), std::string{ street->GetName() }, monopoly::Money{ street->GetPrice() }
    });

    // Множители аренды по уровню застройки (std::array в property.cpp)
    const int rentBeforeBuilding = street->CalcRent();
    street->Build();

    // Правило аренды в поле std::function
    monopoly::RentCalculator<monopoly::Property> calculator([](int rent) { return rent; });
    const int regularRent = calculator.Calculate(*street);
    auto& payer = players.at(2);
    payer.Pay(regularRent);
    owner.Receive(regularRent);
    monopoly::PrintAction(monopoly::RentPayment{ payer.GetId(), street->GetOwnerId(), monopoly::Money{ regularRent } });

    owner.BuyProperty(station);
    owner.MortgageProperty(*station);
    monopoly::PrintAction(monopoly::Mortgage{
        owner.GetId(), std::string{ station->GetName() }, monopoly::Money{ station->GetMortgageValue() }
    });

    std::cout << "\n4. Лямбда-функции в алгоритмах" << std::endl;
    // Преобразование цен клеток в Money (transform)
    std::vector<monopoly::Money> prices;
    std::ranges::transform(board, std::back_inserter(prices), [](const PropertyPointer& property)
    {
        return monopoly::Money{ property->GetPrice() };
    });

    // Обобщённая лямбда для вывода Money и Property
    const auto printValue = [](const auto& value) { std::cout << "  " << value << std::endl; };
    std::cout << "Цены клеток (transform):" << std::endl;
    std::ranges::for_each(prices, printValue);

    std::cout << "\n5. Захват переменных" << std::endl;
    std::cout << "До покупки лимит изменён с 210 до " << limit << std::endl;
    std::cout << "По значению [limit]: " << offersAtSavedLimit << std::endl;
    std::cout << "По ссылке [&limit]: " << offersAtCurrentLimit << std::endl;
    // Захват [this] в GetPropertyCount (player.cpp)
    std::cout << "Захват [this] — недвижимость Алексея (GetPropertyCount): " << owner.GetPropertyCount() << std::endl;

    std::cout << "\n6. Правило аренды в поле std::function" << std::endl;
    std::cout << "Аренда до и после застройки (std::array): " << rentBeforeBuilding << " -> " << regularRent
              << std::endl;
    std::cout << "Обычное правило: " << regularRent << std::endl;
    // Смена правила на двойную аренду через SetPolicy
    calculator.SetPolicy([](int rent) { return monopoly::DoubleRentPolicy{}.Apply(rent); });
    std::cout << "Двойное правило: " << calculator.Calculate(*street) << std::endl;

    std::cout << "\n7. Обобщённая лямбда (вывод Money и Property)" << std::endl;
    printValue(monopoly::Money{ street->GetPrice() });
    printValue(*street);
    return 0;
}
