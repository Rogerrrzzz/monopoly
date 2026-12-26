#pragma once

#include "base_property.hpp"

namespace monopoly
{

class Board;

class RailwayStation final : public BaseProperty
{
private:
    const Board& m_board;

public:
    RailwayStation(std::string_view name, const Board& board);
    [[nodiscard]] Money Rent() const override;
};

} // namespace monopoly
