#pragma once

#include <string>
#include <string_view>

namespace monopoly
{

class Game;

class BaseCell
{
private:
    std::string m_name;

public:
    explicit BaseCell(std::string_view name)
        : m_name{ name }
    {
    }

    virtual ~BaseCell() noexcept = default;
    [[nodiscard]] const std::string& GetName() const { return m_name; }

    // Партия знает текущего игрока, банк и колоду
    virtual void OnLand(Game& game) = 0;
};

} // namespace monopoly
