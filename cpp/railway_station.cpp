#include "railway_station.hpp"

#include "board.hpp"

#include <array>

namespace monopoly
{

RailwayStation::RailwayStation(std::string_view name, const Board& board)
    : BaseProperty{ name, Money{ 200 } }
    , m_board{ board }
{
}

Money RailwayStation::Rent() const
{
    if (IsAvailable() || IsMortgaged())
    {
        return Money{ 0 };
    }
    static constexpr std::array<int, 4> RATES{ 25, 50, 100, 200 };
    return Money{ RATES.at(m_board.StationCount(*GetOwner()) - 1) };
}

} // namespace monopoly
