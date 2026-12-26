#include "special_cells.hpp"

#include "game.hpp"

#include <iostream>

namespace monopoly
{

StartCell::StartCell()
    : BaseCell{ "Старт" }
{
}

void StartCell::OnLand(Game& game)
{
    game.ShowLanding();
    // Премия уже начислена во время перемещения
    std::cout << "Остановка на старте. Круг завершён.\n";
}

JailCell::JailCell()
    : BaseCell{ "Тюрьма" }
{
}

void JailCell::OnLand(Game& game)
{
    game.ShowLanding();
    std::cout << "Вы в гостях у заключённых. Пропускать ход не нужно.\n";
}

GoToJailCell::GoToJailCell()
    : BaseCell{ "В тюрьму" }
{
}

void GoToJailCell::OnLand(Game& game)
{
    game.SendToJail();
}

TaxCell::TaxCell(std::string_view name, Money tax)
    : BaseCell{ name }
    , m_tax{ tax }
{
}

void TaxCell::OnLand(Game& game)
{
    game.Charge(m_tax);
}

EventCell::EventCell()
    : BaseCell{ "Шанс" }
{
}

void EventCell::OnLand(Game& game)
{
    game.DrawChance();
}

} // namespace monopoly
