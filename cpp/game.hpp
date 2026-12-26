#pragma once

#include "bank.hpp"
#include "board.hpp"
#include "dice.hpp"
#include "event_deck.hpp"
#include "player.hpp"

#include <random>
#include <string>
#include <vector>

namespace monopoly
{

class Game
{
private:
    // После начала партии игроки остаются на своих местах, в том числе выбывшие
    std::vector<Player> m_players;
    std::size_t m_currentIndex{ 0 };
    int m_round{ 1 };
    Board m_board;
    Bank m_bank;
    Dice m_dice;
    // За один бросок карта может переместить игрока ещё раз
    std::vector<std::string> m_rollMessages;
    EventDeck m_deck;
    std::mt19937 m_random{ std::random_device{}() };

    enum class Action { Build = 2, Sell, Mortgage, Redeem };
    enum class JailExit { Failed, Double, Fine };

    [[nodiscard]] Player& Current() { return m_players[m_currentIndex]; }
    [[nodiscard]] const Player* Winner() const;
    [[nodiscard]] bool PlayTurn();
    [[nodiscard]] bool BeforeRoll();
    [[nodiscard]] JailExit LeaveJail();
    void FreeActions(bool extraRoll);
    void EndTurn();
    void Manage(Action action);
    [[nodiscard]] bool CoverDebt(Money due);
    void Eliminate();

public:
    void Start();

    // Действия клеток и карт для текущего игрока
    void ShowLanding();
    void Move(int steps);
    void MoveTo(int position);
    void MoveToStation();
    void SendToJail();
    void VisitProperty(BaseProperty& item);
    void DrawChance();
    void GiveBonus(Money sum);
    void Charge(Money sum);
};

} // namespace monopoly
