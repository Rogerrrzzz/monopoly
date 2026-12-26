#include "display.hpp"

#include "bank.hpp"
#include "board.hpp"
#include "console.hpp"
#include "player.hpp"
#include "property.hpp"

#include <iostream>

namespace monopoly::display
{

namespace
{

void Banner(std::string_view title)
{
    if (console::HasColour())
    {
        std::cout << "\033[1;38;2;111;231;196m";
    }
    std::cout << "\n    " << title << "\n    ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    if (console::HasColour())
    {
        std::cout << "\033[0m";
    }
}

void Rules()
{
    console::Clear();
    Banner("ПРАВИЛА ПАРТИИ");
    std::cout <<
        "\n    У каждого 1500. Бросайте две кости и двигайтесь по часовой стрелке.\n"
        "    Первые " << Bank::BONUS_ROUNDS << " раундов старт даёт " << Bank::GetStartBonus(1) << " за проход, затем премия отменяется.\n"
        "    Раунд — по ходу каждого игрока. Дубль даёт ещё один бросок.\n"
        "    Третий дубль подряд отправляет в тюрьму без перемещения.\n\n"
        "    На свободной клетке можно купить объект. На чужой платите аренду.\n"
        "    Свои и заложенные объекты не требуют оплаты. Вокзал стоит 200.\n"
        "    Аренда за 1 / 2 / 3 / 4 вокзала составляет 25 / 50 / 100 / 200.\n\n"
        "    Купите оба участка одного цвета для монополии. Базовая аренда\n"
        "    равна 10% цены, для монополии без построек она удваивается.\n"
        "    Множители для 1-4 домов и отеля составляют 3 / 5 / 8 / 12 / 16.\n"
        "    Стройте и продавайте равномерно, разница уровней не больше 1.\n"
        "    Продажа уровня возвращает всю его цену. Залог в группе мешает стройке.\n\n"
        "    Залог объекта без построек даёт 50% цены, выкуп стоит 110% залога.\n"
        "    Для покрытия долга можно продавать уровни и закладывать объекты.\n"
        "    Кто не может рассчитаться, выбывает. Последний участник побеждает.\n";
    console::Pause();

    console::Clear();
    Banner("ТЮРЬМА, ШАНС И ОБОЗНАЧЕНИЯ");
    std::cout <<
        "\n    Обычная остановка в тюрьме считается посещением. После отправки\n"
        "    в тюрьму заплатите 50 или попробуйте выбросить дубль. При дубле\n"
        "    двигайтесь сразу по этому броску без дополнительного хода.\n"
        "    После трёх неудач в начале следующего хода обязателен штраф.\n\n"
        "    Все клетки «Шанс» используют одну колоду из 16 карт. Карта может\n"
        "    принести деньги, назначить платёж или переместить вас на другую\n"
        "    клетку. После перемещения выполняется действие этой клетки.\n\n"
        "    На поле число под названием свободного участка означает цену.\n"
        "    #" << console::PlayerNumber(2) << " — владелец, игрок 2. Д3 — три дома. О — отель. З — залог.\n"
        "    @" << console::PlayerNumber(1) << console::PlayerNumber(3)
        << " — на клетке стоят игроки 1 и 3. Вокзалы в середине сторон.\n"
        "    Цены и полные названия доступны в меню недвижимости.\n";
    console::Pause();
}

} // namespace

bool MainMenu()
{
    for (;;)
    {
        console::Clear();
        Banner("М О Н О П О Л И Я");
        std::cout << "\n    [1]  Новая партия\n"
                     "    [2]  Правила игры\n"
                     "    [0]  Выход\n\n";
        const int command = console::Choice("    Ваш выбор > ", 0, 2);
        if (command != 2)
        {
            return command == 1;
        }
        Rules();
    }
}

void ShowProperties(Board& board, const Player& player)
{
    std::cout << "\n#" << console::PlayerNumber(player.GetId()) << "  " << player.GetName()
              << "   /   Баланс " << player.GetBalance();
    if (player.IsBankrupt())
    {
        std::cout << "   /   Банкрот\n";
        return;
    }
    std::cout << "   /   " << board.At(player.GetPosition()).GetName()
              << (player.IsInJail() ? " (заключён)" : "") << "\n";

    const auto items = board.PropertiesOf(player);
    if (items.empty())
    {
        std::cout << "Недвижимости пока нет.\n";
    }
    for (const BaseProperty* item : items)
    {
        std::cout << "  " << item->GetName() << "   Цена " << item->Quote() << "   Аренда " << item->Rent();
        if (item->IsMortgaged())
        {
            std::cout << "   Залог, выкуп за " << item->GetRedeemCost();
        }
        std::cout << "\n";
        if (const auto* street = dynamic_cast<const Property*>(item))
        {
            const PropertyGroup& group = street->GetGroup();
            std::cout << "    " << group.GetColour() << (group.IsComplete(player) ? " (монополия)" : "")
                      << "   Уровень " << street->GetLevel() << "/5   Постройка " << group.GetBuildCost();
            if (group.HasMortgage())
            {
                std::cout << "   Стройка закрыта";
            }
            std::cout << "\n";
        }
    }
}

void ShowWinner(const Player& winner)
{
    console::Clear();
    Banner("ПАРТИЯ ЗАВЕРШЕНА");
    std::cout << "\n    Победитель — " << winner.GetName() << " (#" << console::PlayerNumber(winner.GetId()) << ")\n"
              << "    Итоговый баланс: " << winner.GetBalance() << "\n";
}

} // namespace monopoly::display
