#pragma once

#include <span>
#include <string>

namespace monopoly
{

class Player;
class Board;
class Dice;

namespace display
{

[[nodiscard]] bool MainMenu();
void ShowBoard(const Board& board, std::span<const Player> players, const Player& current, int round);
void ShowProperties(Board& board, const Player& player);
void ShowRoll(const Board& board, std::span<const Player> players, const Player& current, int round,
              const Dice& dice, std::span<const std::string> messages);
void ShowWinner(const Player& winner);

} // namespace display
} // namespace monopoly
