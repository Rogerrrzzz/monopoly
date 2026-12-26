#include "display.hpp"

#include "bank.hpp"
#include "board.hpp"
#include "console.hpp"
#include "dice.hpp"
#include "player.hpp"
#include "property.hpp"
#include "special_cells.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>

namespace monopoly::display
{

namespace
{

// На карте показываем короткие подписи, полные имена остаются в объектах клеток
constexpr std::array<std::string_view, Board::SIZE> LABELS{
    "СТАРТ", "Житная", "Нагатин.", "Рижский", "Налог", "? Шанс",
    "Тюрьма", "Полянка", "Сретенка", "Курский", "Рязанский", "Вавилова",
    "? Шанс", "Тверская", "Пушкинская", "Казанский", "? Шанс", "Сверхналог",
    "В тюрьму", "Гоголев.", "Кутузов.", "Ленинград.", "М. Бронная", "Арбат"
};

std::string Paint(std::string_view code, const std::string& value)
{
    if (!console::HasColour())
    {
        return value;
    }
    return "\033[" + std::string{ code } + "m" + value + "\033[0m";
}

std::string Fit(std::string value, int width, bool centre = true)
{
    int length = 0;
    for (std::size_t i = 0; i < value.size(); ++i)
    {
        // Коды цвета не занимают места на экране
        if (value[i] == '\033')
        {
            const auto end = value.find('m', i);
            if (end != std::string::npos)
            {
                i = end;
                continue;
            }
        }
        if ((value[i] & 0xC0) != 0x80 && ++length > width)
        {
            value.resize(i);
            return value;
        }
    }
    const int left = centre ? (width - length) / 2 : 0;
    return std::string(left, ' ') + value + std::string(width - length - left, ' ');
}

std::string_view CellColour(int index)
{
    switch (index)
    {
    case 1: case 2:   return "1;97;48;2;127;76;53";
    case 7: case 8:   return "1;30;48;2;246;152;203";
    case 10: case 11: return "1;30;48;2;253;167;69";
    case 13: case 14: return "1;97;48;2;180;42;55";
    case 19: case 20: return "1;97;48;2;21;115;79";
    case 22: case 23: return "1;97;48;2;38;82;173";
    case 3: case 9:
    case 15: case 21: return "1;97;48;2;58;74;96";
    case 5: case 12:
    case 16:          return "1;30;48;2;251;219;112";
    case 0:           return "1;30;48;2;111;231;196";
    default:          return "1;97;48;2;85;79;107";
    }
}

constexpr std::string_view HIGHLIGHT = "1;30;48;2;255;197;61";
constexpr std::string_view OCCUPIED = "1;30;48;2;194;244;230";
constexpr std::string_view ACTIVE_PLAYER = "1;30;48;2;111;231;196";

std::string CellDetails(const BaseCell& cell, int index, std::span<const Player> players,
                        int width, int round, const Player* hidden, bool highlight)
{
    const auto style = highlight ? HIGHLIGHT : OCCUPIED;
    std::string tokens;
    for (const Player& player : players)
    {
        if (&player != hidden && !player.IsBankrupt() && player.GetPosition() == index)
        {
            tokens += console::PlayerNumber(player.GetId(), style);
        }
    }

    std::string info;
    if (const auto* item = dynamic_cast<const BaseProperty*>(&cell))
    {
        if (item->IsAvailable())
        {
            info = std::to_string(item->Quote().Value());
        }
        else
        {
            info = "#" + console::PlayerNumber(item->GetOwner()->GetId(), tokens.empty() ? "0" : style);
            if (item->IsMortgaged())
            {
                info += "З";
            }
            else if (const auto* street = dynamic_cast<const Property*>(item))
            {
                const int level = street->GetLevel();
                if (level > 0)
                {
                    info += level == Property::MAX_LEVEL ? "О" : "Д" + std::to_string(level);
                }
            }
        }
    }
    else if (const auto* tax = dynamic_cast<const TaxCell*>(&cell))
    {
        info = "-" + std::to_string(tax->GetTax().Value());
    }
    else if (index == 0 && round <= Bank::BONUS_ROUNDS)
    {
        info = "+" + std::to_string(Bank::GetStartBonus(round).Value());
    }

    if (!tokens.empty())
    {
        return Paint(style, Fit(info + " @" + tokens, width));
    }
    return Fit(info, width);
}

std::string Border(int width, std::string_view left, std::string_view joint, std::string_view right)
{
    std::string result{ left };
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            result += "─";
        }
        if (i == 6)
        {
            result += right;
        }
        else if ((i == 0 || i == 5) && left == "├")
        {
            result += "┼";
        }
        else
        {
            result += joint;
        }
    }
    return result + "\n";
}

using CentreLines = std::array<std::string, 14>;

struct RollFrame
{
    int first;
    int second;
    bool rolling;
    std::span<const std::string> messages;
};

std::string DieLine(int value, int row)
{
    constexpr std::string_view faces[6][3]{
        { "       ", "   ●   ", "       " },
        { " ●     ", "       ", "     ● " },
        { " ●     ", "   ●   ", "     ● " },
        { " ●   ● ", "       ", " ●   ● " },
        { " ●   ● ", "   ●   ", " ●   ● " },
        { " ●   ● ", " ●   ● ", " ●   ● " }
    };
    if (row == 0)
    {
        return "╭───────╮";
    }
    if (row == 4)
    {
        return "╰───────╯";
    }
    return value == 0 ? "│       │" : "│" + std::string{ faces[value - 1][row - 1] } + "│";
}

CentreLines RollCentre(const Board& board, const Player& current, int width, const RollFrame& frame)
{
    CentreLines lines;
    lines.fill(std::string(width, ' '));
    lines[1] = Fit("ХОД   @" + console::PlayerNumber(current.GetId()) + "  " + current.GetName()
        + "   /   Баланс " + std::to_string(current.GetBalance().Value()), width);

    constexpr int diceWidth = 9 + 4 + 9;
    const int left = (width - diceWidth) / 2;
    for (int row = 0; row < 5; ++row)
    {
        lines[3 + row] = std::string(left, ' ')
            + Paint("1;38;2;22;48;61;48;2;239;249;246", DieLine(frame.first, row)) + "    "
            + Paint("1;38;2;22;48;61;48;2;239;249;246", DieLine(frame.second, row))
            + std::string(width - diceWidth - left, ' ');
    }
    if (frame.rolling)
    {
        lines[8] = Fit("Бросок...", width);
        return lines;
    }

    lines[8] = Fit("Кости   [ " + std::to_string(frame.first) + " ]  [ " + std::to_string(frame.second)
        + " ]   Сумма " + std::to_string(frame.first + frame.second), width);
    const int position = current.GetPosition();
    const std::string destination = current.IsInJail() ? "В тюрьме   /   клетка " + std::to_string(position) :
        "Клетка " + std::to_string(position) + "   /   " + board.At(position).GetName();
    const std::string token = "@" + console::PlayerNumber(current.GetId(), HIGHLIGHT);
    lines[9] = Paint(HIGHLIGHT, Fit(token + "   →   " + destination, width));
    std::size_t row = 10;
    for (const auto& message : frame.messages)
    {
        if (row == lines.size())
        {
            break;
        }
        lines[row++] = Fit(message, width);
    }
    return lines;
}

CentreLines Centre(const Board& board, std::span<const Player> players, const Player& current, int width)
{
    CentreLines lines;
    lines.fill(std::string(width, ' '));
    lines[2] = Fit("    # Игрок             Баланс    Позиция", width, false);
    int row = 3;
    for (const Player& player : players)
    {
        const bool active = &player == &current;
        std::string text = active ? "  > " : "    ";
        text += console::PlayerNumber(player.GetId(), active ? ACTIVE_PLAYER : "0");
        text += " " + Fit(player.GetName(), 18, false);
        if (player.IsBankrupt())
        {
            text += "Банкрот";
        }
        else
        {
            text += Fit(std::to_string(player.GetBalance().Value()), 10, false);
            text += player.IsInJail() ? "В тюрьме" : board.At(player.GetPosition()).GetName();
        }
        text = Fit(text, width, false);
        lines[row++] = active ? Paint(ACTIVE_PLAYER, text) : text;
    }
    lines[8] = Fit("Ходит " + current.GetName() + "   /   " + board.At(current.GetPosition()).GetName(), width);
    lines[9] = Fit(current.IsInJail() ? "В тюрьме. Неудачных попыток: " +
        std::to_string(current.GetFailedAttempts()) + " из 3" : "Движение по часовой стрелке", width);
    lines[11] = Fit("@" + console::PlayerNumber(1) + console::PlayerNumber(3)
        + "  игроки 1 и 3     #" + console::PlayerNumber(2) + "  владелец 2", width);
    lines[12] = Fit("Д2  два дома     О  отель     З  залог", width);
    return lines;
}

void DrawBoard(const Board& board, std::span<const Player> players, const Player& current, int round,
               const RollFrame* frame)
{
    const int width = std::clamp((console::Width() - 9) / 7, 10, 16);
    const int centreWidth = 5 * width + 4;
    auto centre = frame ? RollCentre(board, current, centreWidth, *frame)
                        : Centre(board, players, current, centreWidth);
    centre[0] = Paint("1;36", Fit("М О Н О П О Л И Я    /    РАУНД " + std::to_string(round), centreWidth));
    const Player* hidden = frame && frame->rolling ? &current : nullptr;
    std::ostringstream out;
    if (console::HasColour())
    {
        out << "\033[H";
    }
    auto cellLine = [&](int index, int line)
    {
        const bool highlight = !hidden && current.GetPosition() == index;
        if (line == 0)
        {
            std::string label{ LABELS[index] };
            if (highlight && !console::HasColour())
            {
                return ">" + Fit(label, width - 1);
            }
            if (index % 6 == 3 && width >= 15)
            {
                label += " вкз.";
            }
            return Paint(highlight && frame ? HIGHLIGHT : CellColour(index), Fit(label, width));
        }
        return CellDetails(board.At(index), index, players, width, round, hidden, highlight);
    };

    // Сверху слева направо идут клетки 6-12, внизу — 0, 23, ..., 18
    auto fullRow = [&](int start, int step)
    {
        for (int line = 0; line < 2; ++line)
        {
            out << "│";
            for (int col = 0; col < 7; ++col)
            {
                const int index = (start + col * step + Board::SIZE) % Board::SIZE;
                out << cellLine(index, line) << "│";
            }
            out << '\n';
        }
    };

    out << Border(width, "┌", "┬", "┐");
    fullRow(6, 1);
    out << Border(width, "├", "┴", "┤");
    std::string bar;
    for (int i = 0; i < width; ++i)
    {
        bar += "─";
    }
    int row = 0;
    for (int side = 1; side <= 5; ++side)
    {
        for (int line = 0; line < 2; ++line)
        {
            out << "│" << cellLine(6 - side, line) << "│" << centre[row++] << "│"
                << cellLine(12 + side, line) << "│\n";
        }
        if (side < 5)
        {
            out << "├" << bar << "┤" << centre[row++] << "├" << bar << "┤\n";
        }
    }
    out << Border(width, "├", "┬", "┤");
    fullRow(0, -1);
    out << Border(width, "└", "┴", "┘");
    std::cout << out.str() << std::flush;
}

} // namespace

void ShowBoard(const Board& board, std::span<const Player> players, const Player& current, int round)
{
    console::Clear();
    DrawBoard(board, players, current, round, nullptr);
}

void ShowRoll(const Board& board, std::span<const Player> players, const Player& current, int round,
              const Dice& dice, std::span<const std::string> messages)
{
    console::Clear();
    if (console::HasColour())
    {
        // Промежуточные грани нужны только для отрисовки. Игровые кости уже брошены.
        std::cout << "\033[?25l";
        for (int i = 0; i < 6; ++i)
        {
            const int first = 1 + (dice.GetFirst() + i) % 6;
            const int second = 1 + (dice.GetSecond() + 5 * i) % 6;
            const RollFrame frame{ first, second, true, {} };
            DrawBoard(board, players, current, round, &frame);
            std::this_thread::sleep_for(std::chrono::milliseconds{ 45 + 10 * i });
        }
        std::cout << "\033[?25h";
    }
    const RollFrame result{ dice.GetFirst(), dice.GetSecond(), false, messages };
    DrawBoard(board, players, current, round, &result);
}

} // namespace monopoly::display
