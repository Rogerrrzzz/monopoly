#pragma once

#include <random>

namespace monopoly
{

class Dice
{
private:
    int m_first{ 0 };
    int m_second{ 0 };

public:
    void Roll(std::mt19937& random);
    [[nodiscard]] int GetFirst() const { return m_first; }
    [[nodiscard]] int GetSecond() const { return m_second; }
    [[nodiscard]] int Sum() const { return m_first + m_second; }
    [[nodiscard]] bool IsDouble() const { return m_first != 0 && m_first == m_second; }
};

} // namespace monopoly
