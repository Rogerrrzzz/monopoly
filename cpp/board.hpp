#pragma once

#include "base_cell.hpp"
#include "property_group.hpp"

#include <array>
#include <memory>
#include <vector>

namespace monopoly
{

class BaseProperty;

class Board
{
public:
    static constexpr int SIZE = 24;
    static constexpr int JAIL = 6;
    static constexpr int ARBAT = 23;

private:
    std::array<PropertyGroup, 6> m_groups{
        PropertyGroup{ "Коричневая", Money{ 50 } },
        PropertyGroup{ "Розовая", Money{ 50 } },
        PropertyGroup{ "Оранжевая", Money{ 100 } },
        PropertyGroup{ "Красная", Money{ 100 } },
        PropertyGroup{ "Зелёная", Money{ 150 } },
        PropertyGroup{ "Синяя", Money{ 200 } }
    };
    std::vector<std::unique_ptr<BaseCell>> m_cells;

    void AddStreet(std::string_view name, int price, PropertyGroup& group);

public:
    Board();
    // Вокзалы и участки ссылаются на это поле и его группы
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;

    [[nodiscard]] BaseCell& At(int position);
    [[nodiscard]] const BaseCell& At(int position) const;
    [[nodiscard]] std::vector<BaseProperty*> PropertiesOf(const Player& player);
    [[nodiscard]] int StationCount(const Player& player) const;
    [[nodiscard]] int StepsToStation(int position) const;
    [[nodiscard]] bool Move(Player& player, int steps) const;
    void SendToJail(Player& player) const;
};

} // namespace monopoly
