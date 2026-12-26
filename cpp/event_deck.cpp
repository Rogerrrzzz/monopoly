#include "event_deck.hpp"

#include <algorithm>

namespace monopoly
{

EventDeck::EventDeck()
    : m_cards{
        { "Банк выплачивает вам дивиденды", Effect::Bonus, Money{ 100 } },
        { "Вы выиграли в лотерею", Effect::Bonus, Money{ 150 } },
        { "Вы получили наследство", Effect::Bonus, Money{ 200 } },
        { "Возврат излишне уплаченных налогов", Effect::Bonus, Money{ 50 } },
        { "Ваши инвестиции принесли прибыль", Effect::Bonus, Money{ 100 } },

        { "Штраф за превышение скорости", Effect::Fine, Money{ 50 } },
        { "Оплатите медицинские услуги", Effect::Fine, Money{ 100 } },
        { "Оплатите обучение", Effect::Fine, Money{ 150 } },
        { "Ваш бизнес понёс убытки", Effect::Fine, Money{ 100 } },
        { "Оплатите ремонт автомобиля", Effect::Fine, Money{ 50 } },

        { "Отправляйтесь на старт", Effect::Start },
        { "Отправляйтесь в тюрьму без премии за старт", Effect::Jail },
        { "Сделайте три шага назад", Effect::BackThree },
        { "Продвиньтесь на три клетки вперёд", Effect::ForwardThree },
        { "Отправляйтесь на следующий вокзал", Effect::NextStation },
        { "Отправляйтесь на Арбат", Effect::Arbat }
    }
{
}

void EventDeck::Shuffle(std::mt19937& random)
{
    std::ranges::shuffle(m_cards, random);
}

EventCard EventDeck::DrawCard()
{
    EventCard card = m_cards.front();
    m_cards.pop_front();
    return card;
}

void EventDeck::ReturnCard(const EventCard& card)
{
    m_cards.push_back(card);
}

} // namespace monopoly
