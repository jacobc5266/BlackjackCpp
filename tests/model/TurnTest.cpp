//
// Created by Jacob Candelaria on 11/10/26.
//

#include "gtest/gtest.h"
#include "model/Player.h"
#include "model/Turn.h"
#include "model/Card.h"
#include "model/Hand.h"
#include "../TestUtilities.h"
#include "model/Round.h"
#include "utils/GameIO.h"

class TurnTest : public ::testing::Test {
protected:
    Player player = TestUtilities::getTestPlayer();
    std::vector<Player> players{player};
    std::vector<Card> cards = TestUtilities::getTestCards();
    Shoe shoe{cards};
    const std::string PLAYER_ID = player.getPlayerId();
    const std::string GAME_ID = player.getGameId();
    const Round round{GAME_ID, 1, shoe, players};
    const std::string ROUND_ID = "R001";
    const Strategy &STRATEGY = player.getStrategy();
    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    Card dealerUpCardTen = cards.back();

    void SetUp() override {
        GameIO::setGameplayOutputEnabled(false);
    }

    void TearDown() override {
        GameIO::setGameplayOutputEnabled(true);
    }
};

TEST_F(TurnTest, dealCard_initialDeal_createsNewHandAndDealsOneCard) {
    turn.dealCard();

    ASSERT_EQ(1, turn.getHands().size());
    ASSERT_EQ(1, turn.getHands().at(0).getCards().size());
}

TEST_F(TurnTest, dealCard_withEmptyHand_initializesHandAndDealsOneCard) {
    turn.getHands().clear();
    EXPECT_TRUE(turn.getHands().empty());

    turn.dealCard();

    EXPECT_FALSE(turn.getHands().empty());
    EXPECT_EQ(1, turn.getHands().size());
}

TEST_F(TurnTest, processMovesForTurn_singleHandWithTwoTens_resultsInStay) {
    Shoe shoe{{cards.at(24), cards.at(25)}}; // King of Clubs & King of Spades

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    ASSERT_EQ(1, turn.getHands().size());
    ASSERT_EQ(2, turn.getHands().at(0).getCards().size());
}

TEST_F(TurnTest, processMovesForTurn_singleHandHitsUntil18_resultsInStay) {
    std::vector<Card> testCards;
    testCards.reserve(9);
    for (int i = 0; i < 9; i++) {
        testCards.push_back(cards.at(2));
    }

    Shoe shoe{testCards};
    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    ASSERT_EQ(1, turn.getHands().size());
    ASSERT_EQ(9, turn.getHands().front().getCards().size());
    ASSERT_EQ(18, turn.getHands().front().getFinalHandValue());
}

TEST_F(TurnTest, processMovesForTurn_singleHand11_doublesDownThenStays) {
    Shoe shoe{
        {
            cards.at(24), // King of Clubs
            cards.at(14), // 8 of Diamonds
            cards.at(4) // 3 of Clubs
        }
    };

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    const std::string handId = turn.getHands().front().getHandId();

    ASSERT_EQ("DD", turn.getMoveMap().at(handId).front());
    ASSERT_EQ(3, turn.getHands().front().getCards().size());
    ASSERT_EQ(21, turn.getHands().front().getFinalHandValue());
}

TEST_F(TurnTest, processMovesForTurn_singleHand13HitsThenStays_busts) {
    Shoe shoe{
        {
            cards.at(24), // King of Clubs
            cards.at(24), // King of Clubs
            cards.at(4) // 3 of Clubs
        }
    };

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    const std::string handId = turn.getHands().front().getHandId();

    ASSERT_EQ("H", turn.getMoveMap().at(handId).front());
    ASSERT_EQ(3, turn.getHands().front().getCards().size());
    ASSERT_TRUE(Hand::isBust(turn.getHands().front().getFinalHandValue()));
    ASSERT_EQ(23, turn.getHands().front().getFinalHandValue());
}

TEST_F(TurnTest, processMovesForTurn_singleHandBlackjack_stays) {
    Shoe shoe{
        {
            cards.at(24), // King of Clubs
            cards.at(0) // Ace of Clubs
        }
    };

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    const std::string handId = turn.getHands().front().getHandId();

    ASSERT_TRUE(turn.getMoveMap().at(handId).empty());
    ASSERT_EQ(2, turn.getHands().front().getCards().size());
    ASSERT_EQ(21, turn.getHands().front().getFinalHandValue());
}

TEST_F(TurnTest, processRoundMoves_multipleHands_processesMovesForEachHand) {
    Shoe shoe{
        {
            cards.at(24), // King of Clubs
            cards.at(25), // King of Spades
            cards.at(0), // Ace of Clubs
            cards.at(1) // Ace of Spades
        }
    };

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };
    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    EXPECT_EQ("Sp", turn.getMoveMap().at(turn.getHands().front().getHandId()).front());
    EXPECT_EQ("St", turn.getMoveMap().at(turn.getHands().front().getHandId()).back());
    EXPECT_EQ(2, turn.getHands().size());
    EXPECT_EQ(2, turn.getHands().at(0).getCards().size());
    EXPECT_EQ(2, turn.getHands().at(1).getCards().size());
    EXPECT_EQ(21, turn.getHands().at(0).getFinalHandValue());
    EXPECT_EQ(21, turn.getHands().at(1).getFinalHandValue());
}

TEST_F(TurnTest, processMovesForTurn_fourAces_resplitsIntoFourHands) {
    Shoe shoe{
        {
            cards.at(25), // King of Spades
            cards.at(24), // King of Clubs
            cards.at(25), // King of Spades
            cards.at(25), // King of Spades
            cards.at(1), // Ace of Spades
            cards.at(0), // Ace of Clubs
            cards.at(1), // Ace of Spades
            cards.at(1) // Ace of Spades
        }
    };

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };

    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    ASSERT_EQ(4, turn.getHands().size());

    for (const Hand &hand: turn.getHands()) {
        EXPECT_TRUE(hand.isFromSplit());
        EXPECT_EQ(2, hand.getCards().size());
        EXPECT_EQ(21, hand.getFinalHandValue());
        EXPECT_FALSE(hand.isBlackjack());
    }
}

TEST_F(TurnTest, processMovesForTurn_allAces_resplitsIntoFourHands) {
    Shoe shoe{
        {
            cards.at(0), // Ace of Clubs
            cards.at(0), // Ace of Clubs
            cards.at(0), // Ace of Clubs
            cards.at(0), // Ace of Clubs
            cards.at(0), // Ace of Clubs
            cards.at(0), // Ace of Clubs
            cards.at(0), // Ace of Clubs
            cards.at(0) // Ace of Clubs
        }
    };

    Turn turn{
        PLAYER_ID,
        GAME_ID,
        ROUND_ID,
        shoe,
        STRATEGY
    };

    turn.dealCard();
    turn.dealCard();

    turn.processMovesForTurn(dealerUpCardTen, round);

    ASSERT_EQ(4, turn.getHands().size());

    for (const Hand &hand: turn.getHands()) {
        EXPECT_TRUE(hand.isFromSplit());
        EXPECT_EQ(2, hand.getCards().size());
        EXPECT_EQ(12, hand.getFinalHandValue());
        EXPECT_FALSE(hand.isBlackjack());
    }
}
