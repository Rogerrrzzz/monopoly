#include "board.hpp"

#include "player.hpp"
#include "property.hpp"
#include "railway_station.hpp"
#include "special_cells.hpp"

#include <algorithm>
#include <cassert>

namespace monopoly
{

Board::Board()
{
    m_cells.reserve(SIZE);

    // Левая сторона, движение снизу вверх
    m_cells.push_back(std::make_unique<StartCell>());
    AddStreet("Житная улица", 60, m_groups[0]);
    AddStreet("Нагатинская улица", 60, m_groups[0]);
    m_cells.push_back(std::make_unique<RailwayStation>("Рижский вокзал", *this));
    m_cells.push_back(std::make_unique<TaxCell>("Подоходный налог", Money{ 100 }));
    m_cells.push_back(std::make_unique<EventCell>());

    // Верхняя сторона
    m_cells.push_back(std::make_unique<JailCell>());
    AddStreet("Улица Полянка", 140, m_groups[1]);
    AddStreet("Улица Сретенка", 140, m_groups[1]);
    m_cells.push_back(std::make_unique<RailwayStation>("Курский вокзал", *this));
    AddStreet("Рязанский проспект", 180, m_groups[2]);
    AddStreet("Улица Вавилова", 180, m_groups[2]);

    // Правая сторона
    m_cells.push_back(std::make_unique<EventCell>());
    AddStreet("Тверская улица", 220, m_groups[3]);
    AddStreet("Пушкинская улица", 220, m_groups[3]);
    m_cells.push_back(std::make_unique<RailwayStation>("Казанский вокзал", *this));
    m_cells.push_back(std::make_unique<EventCell>());
    m_cells.push_back(std::make_unique<TaxCell>("Сверхналог", Money{ 200 }));

    // Нижняя сторона
    m_cells.push_back(std::make_unique<GoToJailCell>());
    AddStreet("Гоголевский бульвар", 300, m_groups[4]);
    AddStreet("Кутузовский проспект", 320, m_groups[4]);
    m_cells.push_back(std::make_unique<RailwayStation>("Ленинградский вокзал", *this));
    AddStreet("Малая Бронная улица", 350, m_groups[5]);
    AddStreet("Арбат", 400, m_groups[5]);
    assert(m_cells.size() == SIZE);
}

void Board::AddStreet(std::string_view name, int price, PropertyGroup& group)
{
    auto street = std::make_unique<Property>(name, Money{ price }, group);
    group.Add(*street);
    m_cells.push_back(std::move(street));
}

BaseCell& Board::At(int position)
{
    return *m_cells.at(position);
}

const BaseCell& Board::At(int position) const
{
    return *m_cells.at(position);
}

std::vector<BaseProperty*> Board::PropertiesOf(const Player& player)
{
    std::vector<BaseProperty*> result;
    for (const auto& cell : m_cells)
    {
        auto* item = dynamic_cast<BaseProperty*>(cell.get());
        if (item && item->GetOwner() == &player)
        {
            result.push_back(item);
        }
    }
    return result;
}

int Board::StationCount(const Player& player) const
{
    return static_cast<int>(std::ranges::count_if(m_cells, [&player](const auto& cell)
    {
        const auto* station = dynamic_cast<const RailwayStation*>(cell.get());
        return station && station->GetOwner() == &player;
    }));
}

int Board::StepsToStation(int position) const
{
    // Вокзалы расположены в середине каждой стороны, через шесть клеток
    constexpr int side = SIZE / 4;
    return side - (position + side / 2) % side;
}

bool Board::Move(Player& player, int steps) const
{
    const int destination = player.GetPosition() + steps;
    player.SetPosition((destination % SIZE + SIZE) % SIZE);
    return destination >= SIZE;
}

void Board::SendToJail(Player& player) const
{
    player.SetPosition(JAIL);
    player.GoToJail();
}

} // namespace monopoly
