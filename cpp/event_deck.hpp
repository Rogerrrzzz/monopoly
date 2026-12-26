#pragma once

#include "event_card.hpp"

#include <deque>
#include <random>

namespace monopoly
{

class EventDeck
{
private:
    std::deque<EventCard> m_cards;

public:
    EventDeck();
    void Shuffle(std::mt19937& random);
    [[nodiscard]] EventCard DrawCard();
    void ReturnCard(const EventCard& card);
};

} // namespace monopoly
