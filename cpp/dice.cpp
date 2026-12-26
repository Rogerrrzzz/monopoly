#include "dice.hpp"

namespace monopoly
{

void Dice::Roll(std::mt19937& random)
{
    std::uniform_int_distribution<int> face{ 1, 6 };
    m_first = face(random);
    m_second = face(random);
}

} // namespace monopoly
