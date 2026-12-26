#include "game.hpp"

#include "console.hpp"
#include "display.hpp"
#include "property.hpp"
#include "property_action.hpp"

#include <algorithm>
#include <iostream>

namespace monopoly
{

void Game::Start()
{
    console::Clear();
    std::cout << "НОВАЯ ПАРТИЯ\n\n";
    const int count = console::Choice("Количество игроков (2-4) > ", 2, 4);
    m_players.reserve(count);
    for (int id = 1; id <= count; ++id)
    {
        m_players.emplace_back(id, console::ReadName(id));
    }
    m_deck.Shuffle(m_random);

    while (!Winner())
    {
        if (!PlayTurn())
        {
            return;
        }
        const int previousRound = m_round;
        EndTurn();
        if (previousRound == Bank::BONUS_ROUNDS && m_round > previousRound && !Winner())
        {
            console::Clear();
            std::cout << "РАУНД " << m_round << "\n\n"
                      << "Премия за прохождение старта отменена до конца партии.\n";
            console::Pause();
        }
    }
    display::ShowWinner(*Winner());
    console::Pause();
}

const Player* Game::Winner() const
{
    const Player* last = nullptr;
    for (const Player& player : m_players)
    {
        if (!player.IsBankrupt())
        {
            if (last)
            {
                return nullptr;
            }
            last = &player;
        }
    }
    return last;
}

void Game::EndTurn()
{
    do
    {
        m_currentIndex = (m_currentIndex + 1) % m_players.size();
        // Считаем переход через начало очереди, даже если первый игрок уже выбыл
        if (m_currentIndex == 0)
        {
            ++m_round;
        }
    } while (Current().IsBankrupt());
}

bool Game::BeforeRoll()
{
    for (;;)
    {
        display::ShowBoard(m_board, m_players, Current(), m_round);
        std::cout << (Current().IsInJail() ? "[1 / Enter] Выход из тюрьмы" : "[1 / Enter] Бросить кости")
                  << "   [2] Моя недвижимость   [3] Все игроки\n"
                  << "[0] Завершить партию\n";
        switch (console::Choice("Ваш выбор > ", 0, 3, 1))
        {
        case 0:
            if (console::Confirm("Завершить партию без сохранения?"))
            {
                return false;
            }
            break;
        case 1:
            return true;
        case 2:
            console::Clear();
            display::ShowProperties(m_board, Current());
            console::Pause();
            break;
        case 3:
            console::Clear();
            for (const Player& player : m_players)
            {
                display::ShowProperties(m_board, player);
            }
            console::Pause();
            break;
        }
    }
}

bool Game::PlayTurn()
{
    int doubles = 0;
    for (;;)
    {
        if (doubles == 0 && !BeforeRoll())
        {
            return false;
        }

        m_rollMessages.clear();
        Player& player = Current();
        bool usedJailRoll = false;
        if (player.IsInJail())
        {
            console::Clear();
            std::cout << "ХОД   " << player.GetName() << "   /   Баланс " << player.GetBalance() << "\n\n";
            const JailExit result = LeaveJail();
            if (result == JailExit::Failed)
            {
                console::Pause();
                return true;
            }
            usedJailRoll = result == JailExit::Double;
        }
        if (!usedJailRoll)
        {
            m_dice.Roll(m_random);
        }

        const bool extraRoll = !usedJailRoll && m_dice.IsDouble();
        if (extraRoll)
        {
            ++doubles;
            if (doubles == 3)
            {
                m_rollMessages.emplace_back("Третий дубль подряд! Перемещение отменяется.");
                SendToJail();
                console::Pause();
                return true;
            }
            m_rollMessages.push_back("Дубль " + std::to_string(doubles) + " из 3.");
        }

        Move(m_dice.Sum());
        if (player.IsBankrupt() || player.IsInJail())
        {
            console::Pause();
            return true;
        }

        console::Pause("Баланс после хода: " + std::to_string(player.GetBalance().Value()) + ".   ");
        FreeActions(extraRoll);
        if (!extraRoll)
        {
            return true;
        }
    }
}

Game::JailExit Game::LeaveJail()
{
    Player& player = Current();
    std::cout << "Тюрьма. Неудачных попыток: " << player.GetFailedAttempts()
              << " из " << Player::MAX_ATTEMPTS << ".\n";
    if (player.GetFailedAttempts() < Player::MAX_ATTEMPTS)
    {
        std::cout << "[1] Попытаться выбросить дубль   [2] Заплатить " << m_bank.GetJailFine() << "\n";
        const int choice = console::Choice("Ваш выбор > ", 1, 2);
        // До последней попытки штраф добровольный
        bool payFine = choice == 2;
        if (payFine && !player.CanPay(m_bank.GetJailFine()))
        {
            std::cout << "Если имущества не хватит, вы обанкротитесь. При отказе бросаем кости.\n";
            payFine = console::Confirm("Продолжить оплату штрафа?");
        }
        if (!payFine)
        {
            m_dice.Roll(m_random);
            if (!player.TryRelease(m_dice))
            {
                ShowLanding();
                std::cout << "Дубля нет. Ход переходит следующему игроку.\n";
                return JailExit::Failed;
            }
            m_rollMessages.emplace_back("Дубль! Вы свободны. Дополнительного хода нет.");
            return JailExit::Double;
        }
    }
    else
    {
        std::cout << "Три попытки использованы. Необходимо заплатить штраф.\n";
    }

    if (!CoverDebt(m_bank.GetJailFine()) || !m_bank.CollectJailFine(player))
    {
        return JailExit::Failed;
    }
    player.Release();
    m_rollMessages.emplace_back("Штраф оплачен. Вы свободны.");
    return JailExit::Fine;
}

void Game::FreeActions(bool extraRoll)
{
    for (;;)
    {
        display::ShowBoard(m_board, m_players, Current(), m_round);
        std::cout << "[1] Моя недвижимость   [2] Построить   [3] Продать постройку\n"
                  << "[4] Заложить   [5] Выкупить   [6 / Enter] "
                  << (extraRoll ? "Дополнительный бросок" : "Завершить ход") << "\n";
        const int choice = console::Choice("Ваш выбор > ", 1, 6, 6);
        if (choice == 6)
        {
            return;
        }

        console::Clear();
        if (choice == 1)
        {
            display::ShowProperties(m_board, Current());
        }
        else
        {
            Manage(static_cast<Action>(choice));
        }
        console::Pause();
    }
}

void Game::ShowLanding()
{
    display::ShowRoll(m_board, m_players, Current(), m_round, m_dice, m_rollMessages);
}

void Game::Move(int steps)
{
    Player& player = Current();
    const bool passedStart = m_board.Move(player, steps);
    const Money bonus = Bank::GetStartBonus(m_round);
    if (passedStart && bonus > Money{ 0 })
    {
        m_bank.PayStartBonus(player, m_round);
        m_rollMessages.push_back("Прохождение старта. Банк выплатил " + std::to_string(bonus.Value()) + ".");
    }
    m_board.At(player.GetPosition()).OnLand(*this);
}

void Game::MoveTo(int position)
{
    int steps = position - Current().GetPosition();
    if (steps < 0)
    {
        steps += Board::SIZE;
    }
    Move(steps);
}

void Game::MoveToStation()
{
    Move(m_board.StepsToStation(Current().GetPosition()));
}

void Game::SendToJail()
{
    m_board.SendToJail(Current());
    ShowLanding();
    std::cout << "Вы отправлены в тюрьму. Ход завершён.\n";
}

void Game::DrawChance()
{
    const EventCard card = m_deck.DrawCard();
    m_rollMessages.push_back("ШАНС   " + std::string{ card.text } + ".");
    card.Apply(*this);
    m_deck.ReturnCard(card);
}

void Game::GiveBonus(Money sum)
{
    ShowLanding();
    m_bank.Pay(Current(), sum);
    std::cout << "Банк выплатил " << sum << ".\n";
}

void Game::Charge(Money sum)
{
    ShowLanding();
    std::cout << "Обязательный платёж в банк: " << sum << ".  ";
    if (CoverDebt(sum) && m_bank.Collect(Current(), sum))
    {
        std::cout << "Платёж выполнен.\n";
    }
}

void Game::VisitProperty(BaseProperty& item)
{
    Player& player = Current();
    const auto* street = dynamic_cast<const Property*>(&item);
    if (street)
    {
        m_rollMessages.push_back(street->GetGroup().GetColour() + " группа. Базовая аренда: "
            + std::to_string(street->GetBaseRent().Value()) + ". Постройка: "
            + std::to_string(street->GetGroup().GetBuildCost().Value()) + ".");
    }
    else
    {
        m_rollMessages.emplace_back("Аренда за 1, 2, 3 и 4 вокзала: 25 / 50 / 100 / 200.");
    }
    ShowLanding();

    if (item.IsAvailable())
    {
        std::cout << "Цена: " << item.Quote() << ".  ";
        if (!player.CanPay(item.Quote()))
        {
            std::cout << "Недостаточно денег для покупки. Объект остаётся у банка.\n";
        }
        else if (console::Confirm("Купить недвижимость?") && item.Buy(player, m_bank))
        {
            PrintAction(Purchase{ player.GetId(), item.GetName(), item.Quote() });
            if (street && street->GetGroup().IsComplete(player))
            {
                std::cout << "Собрана монополия! Группа: " << street->GetGroup().GetColour() << ".\n";
            }
        }
        else
        {
            std::cout << "Объект остаётся у банка.\n";
        }
        return;
    }

    Player& owner = *item.GetOwner();
    if (&owner == &player || item.IsMortgaged())
    {
        std::cout << (&owner == &player ? "Это ваша недвижимость. " : "Объект заложен. ")
                  << "Аренда не взимается.\n";
        return;
    }

    const Money rent = item.Rent();
    std::cout << "Владелец: " << owner.GetName() << ". Аренда: " << rent << ".\n";
    if (CoverDebt(rent) && player.PayRent(owner, rent))
    {
        PrintAction(RentPayment{ player.GetId(), owner.GetId(), rent });
    }
}

} // namespace monopoly
