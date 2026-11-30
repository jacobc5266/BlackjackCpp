//
// Created by Jacob Candelaria on 11/12/26.
//

#include "TestUtilities.h"

std::vector<Player> TestUtilities::getTestPlayers() {
    std::vector<Player> players;

    players.emplace_back(GAME_ID, 1, basicStrategy);
    players.emplace_back(GAME_ID, 2, basicStrategy);
    players.emplace_back(GAME_ID, 3, basicStrategy);
    players.emplace_back(GAME_ID, 4, basicStrategy);
    players.emplace_back(GAME_ID, 5, basicStrategy);
    players.emplace_back(GAME_ID, 6, basicStrategy, true);
    players.emplace_back(GAME_ID, 0, dealerStrategy, false, true);

    return players;
}

std::vector<Card> TestUtilities::getTestCards() {
    std::vector<Card> cards;

    cards.emplace_back(Card::Rank::ACE, Card::Suit::CLUBS); // Index 0
    cards.emplace_back(Card::Rank::ACE, Card::Suit::SPADES); // Index 1
    cards.emplace_back(Card::Rank::TWO, Card::Suit::DIAMONDS); // Index 2
    cards.emplace_back(Card::Rank::TWO, Card::Suit::HEARTS); // Index 3
    cards.emplace_back(Card::Rank::THREE, Card::Suit::CLUBS); // Index 4
    cards.emplace_back(Card::Rank::THREE, Card::Suit::SPADES); // Index 5
    cards.emplace_back(Card::Rank::FOUR, Card::Suit::DIAMONDS); // Index 6
    cards.emplace_back(Card::Rank::FOUR, Card::Suit::HEARTS); // Index 7
    cards.emplace_back(Card::Rank::FIVE, Card::Suit::CLUBS); // Index 8
    cards.emplace_back(Card::Rank::FIVE, Card::Suit::SPADES); // Index 9
    cards.emplace_back(Card::Rank::SIX, Card::Suit::DIAMONDS); // Index 10
    cards.emplace_back(Card::Rank::SIX, Card::Suit::HEARTS); // Index 11
    cards.emplace_back(Card::Rank::SEVEN, Card::Suit::CLUBS); // Index 12
    cards.emplace_back(Card::Rank::SEVEN, Card::Suit::SPADES); // Index 13
    cards.emplace_back(Card::Rank::EIGHT, Card::Suit::DIAMONDS); // Index 14
    cards.emplace_back(Card::Rank::EIGHT, Card::Suit::HEARTS); // Index 15
    cards.emplace_back(Card::Rank::NINE, Card::Suit::CLUBS); // Index 16
    cards.emplace_back(Card::Rank::NINE, Card::Suit::SPADES); // Index 17
    cards.emplace_back(Card::Rank::TEN, Card::Suit::DIAMONDS); // Index 18
    cards.emplace_back(Card::Rank::TEN, Card::Suit::HEARTS); // Index 19
    cards.emplace_back(Card::Rank::JACK, Card::Suit::CLUBS); // Index 20
    cards.emplace_back(Card::Rank::JACK, Card::Suit::SPADES); // Index 21
    cards.emplace_back(Card::Rank::QUEEN, Card::Suit::DIAMONDS); // Index 22
    cards.emplace_back(Card::Rank::QUEEN, Card::Suit::HEARTS); // Index 23
    cards.emplace_back(Card::Rank::KING, Card::Suit::CLUBS); // Index 24
    cards.emplace_back(Card::Rank::KING, Card::Suit::SPADES); // Index 25

    return cards;
}

Player TestUtilities::getTestPlayer() {
    return Player{GAME_ID, 1, basicStrategy};
}
