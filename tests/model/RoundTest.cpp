//
// Created by Jacob Candelaria on 10/29/26.
//

#include "gtest/gtest.h"
#include "model/Player.h"
#include <vector>

#include "model/Round.h"
#include "strategy/BasicStrategy.h"
#include "strategy/DealerStrategy.h"
#include "../TestUtilities.h"
#include "utils/GameIO.h"

class RoundTest : public ::testing::Test {
protected:
    std::vector<Player> players = TestUtilities::getTestPlayers();
    const std::string GAME_ID = "G001";
    const BasicStrategy basicStrategy{};
    const DealerStrategy dealerStrategy{};
    std::vector<Card> cards = TestUtilities::getTestCards();
    Shoe shoe{cards};

    void SetUp() override {
        GameIO::setGameplayOutputEnabled(false);
    }

    void TearDown() override {
        GameIO::setGameplayOutputEnabled(true);
    }
};

TEST_F(RoundTest, constructor_createsNewTurnForEachPlayer) {
    std::vector<size_t> previousTurnCounts;

    previousTurnCounts.reserve(players.size());
    for (auto &player: players) {
        previousTurnCounts.push_back(player.getTurns().size());
    }

    Round round{GAME_ID, 1, shoe, players};

    for (int i = 0; i < players.size(); ++i) {
        EXPECT_EQ(
            players[i].getTurns().size(),
            previousTurnCounts[i] + 1
        );
    }
}

TEST_F(RoundTest, constructor_dealsTwoCardsToEachPlayer) {
    Round round(GAME_ID, 1, shoe, players);

    for (auto &player: players) {
        const auto &hands = player.getLastTurn().getHands();

        ASSERT_EQ(hands.size(), 1);
        EXPECT_EQ(hands.front().getCards().size(), 2);
    }
}

TEST_F(RoundTest, constructor_initializesCorrectDealerUpCard) {
    const Round round(GAME_ID, 1, shoe, players);

    const auto &dealerCards = players.back()
                                                        .getLastTurn()
                                                        .getHands()
                                                        .front()
                                                        .getCards();

    ASSERT_EQ(dealerCards.size(), 2);
    EXPECT_EQ(round.getDealerUpCard(), dealerCards.front());
}

TEST_F(RoundTest, constructor_drawsCardsFromProvidedShoe) {
    const auto initialCardCount = shoe.getShoe().size();

    Round round(GAME_ID, 1, shoe, players);

    EXPECT_EQ(shoe.getShoe().size(), initialCardCount - (players.size() * 2));
}

TEST_F(RoundTest, isDealerBlackjack_withDealerBlackjack_returnsTrue) {
    std::vector<Player> players;
    players.emplace_back(GAME_ID, 0, dealerStrategy, false, true);
    Shoe shoe{{cards.at(0), cards.at(24)}};
    Round round(GAME_ID, 1, shoe, players);
    Player& dealer = round.getPlayers().back();
    const Hand& hand = dealer.getLastTurn().getHands().front();

    ASSERT_EQ(2, hand.getCards().size());
    ASSERT_EQ(21, hand.getFinalHandValue());
    ASSERT_TRUE(round.isDealerBlackjack());
}

TEST_F(RoundTest, isDealerBlackjack_noDealerBlackjack_returnsFalse) {
    std::vector<Player> players;
    players.emplace_back(GAME_ID, 0, dealerStrategy, false, true);
    Shoe shoe{{cards.at(24), cards.at(24)}};
    Round round(GAME_ID, 1, shoe, players);
    Player& dealer = round.getPlayers().back();
    const Hand& hand = dealer.getLastTurn().getHands().front();

    ASSERT_EQ(2, hand.getCards().size());
    ASSERT_EQ(20, hand.getFinalHandValue());
    ASSERT_FALSE(round.isDealerBlackjack());
}

TEST_F(RoundTest, isDealerBust_withBust_returnsTrue) {
    std::vector<Player> players;
    players.emplace_back(GAME_ID, 0, dealerStrategy, false, true);
    Shoe shoe{{cards.at(2), cards.at(24), cards.at(24)}};
    Round round(GAME_ID, 1, shoe, players);
    Player& dealer = round.getPlayers().back();
    dealer.getLastTurn().dealCard();
    const Hand& hand = dealer.getLastTurn().getHands().front();

    ASSERT_EQ(3, hand.getCards().size());
    ASSERT_EQ(22, hand.getFinalHandValue());
    ASSERT_TRUE(round.isDealerBust());
}

TEST_F(RoundTest, processTurns_noDealerBlackjackProcessesRoundTurns_isTurnCompleteReturnsTrue) {
    std::vector<Player> players;
    players.emplace_back(GAME_ID, 1, basicStrategy);
    players.emplace_back(GAME_ID, 2, basicStrategy, true);
    players.emplace_back(GAME_ID, 0, dealerStrategy, false, true);
    Shoe shoe{
        {
            cards.at(24),
            cards.at(24),
            cards.at(24),
            cards.at(24),
            cards.at(24),
            cards.at(24)
        }};
    Round round(GAME_ID, 1, shoe, players);

    round.processTurns();

    for (auto& player : round.getPlayers()) {
        Turn turn = player.getLastTurn();
        ASSERT_TRUE(turn.isTurnComplete());
        ASSERT_EQ(1, turn.getHands().size());
        ASSERT_EQ(2, turn.getHands().front().getCards().size());
        ASSERT_EQ(20, turn.getHands().front().getFinalHandValue());
    }
}

TEST_F(RoundTest, processTurns_dealerBlackjackProcessesRoundTurns_doesNotProcessTurns) {
    std::vector<Player> players;
    players.emplace_back(GAME_ID, 1, basicStrategy);
    players.emplace_back(GAME_ID, 2, basicStrategy, true);
    players.emplace_back(GAME_ID, 0, dealerStrategy, false, true);
    Shoe shoe{
        {
            cards.at(0),
            cards.at(24),
            cards.at(24),
            cards.at(24),
            cards.at(24),
            cards.at(24)
        }};
    Round round(GAME_ID, 1, shoe, players);

    round.processTurns();

    for (auto& player : round.getPlayers()) {
        Turn turn = player.getLastTurn();
        ASSERT_FALSE(turn.isTurnComplete());
        ASSERT_EQ(1, turn.getHands().size());
        ASSERT_EQ(2, turn.getHands().front().getCards().size());
        if (!player.isDealer()) {
            ASSERT_EQ(20, turn.getHands().front().getFinalHandValue());
        } else {
            ASSERT_EQ(21, turn.getHands().front().getFinalHandValue());
            ASSERT_TRUE(round.isDealerBlackjack());
        }
    }
}