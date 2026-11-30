//
// Created by Jacob Candelaria on 10/3/26.
//

#include "DeckFactory.h"

std::vector<Card> DeckFactory::createDeck() {
    std::vector<Card> deck;
    deck.reserve(52);
    for (Card::Suit suit : Card::allSuits()) {
        for (Card::Rank rank : Card::allRanks()) {
            deck.emplace_back(rank, suit);
        }
    }
    return deck;
}