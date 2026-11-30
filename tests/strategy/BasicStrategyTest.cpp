//
// Created by Jacob Candelaria on 11/15/26.
//

#include <gtest/gtest.h>
#include "model/Hand.h"
#include "../TestUtilities.h"
#include "strategy/BasicStrategy.h"
#include "./HandValues.h"

class BasicStrategyTest : public ::testing::Test {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

class BasicStrategySplitPairsTests : public ::testing::TestWithParam<TwoCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

class BasicStrategySplitPairsFallbackTests : public ::testing::TestWithParam<TwoCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

class BasicStrategyHardTotalsTests : public ::testing::TestWithParam<TwoCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

class BasicStrategySoftTotalsTests : public ::testing::TestWithParam<TwoCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

class BasicStrategyHardTotalsThreeCardHandTests : public ::testing::TestWithParam<ThreeCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

class BasicStrategySoftTotalsThreeCardHandTests : public ::testing::TestWithParam<ThreeCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const BasicStrategy basicStrategy;
};

TEST_F(BasicStrategyTest, determineMove_callsSplitPairsWhenHandContainsTwoAces_returnsSplit) {
    const Card dealerUpCard = cards.at(13); // 7 of Spades
    hand.addCard(cards.at(0)); // Ace of Clubs
    hand.addCard(cards.at(1)); // Ace of Spades

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    ASSERT_EQ(Move::EMove::SPLIT, move);
}

TEST_F(BasicStrategyTest, determineMove_callsSoftTotalsWhenHandContainsThreeCards_returnsStay) {
    const Card dealerUpCard = cards.at(12); // 7 of Clubs
    hand.addCard(cards.at(12)); // 7 of Clubs
    hand.addCard(cards.at(2)); // 2 of Diamonds
    hand.addCard(cards.at(0)); // Ace of Clubs

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);
    ASSERT_EQ(Move::EMove::STAY, move);
}

TEST_F(BasicStrategyTest, determineMove_threeCardsWithPairCallsHardTotals_returnsStay) {
    const Card dealerUpCard = cards.at(18); // 10 of Diamonds
    hand.addCard(cards.at(12)); // 7 of Clubs
    hand.addCard(cards.at(13)); // 7 of Spades
    hand.addCard(cards.at(4));  // 3 of Clubs


    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    EXPECT_EQ(Move::EMove::STAY, move);
}

TEST_F(BasicStrategyTest, determineMove_handEligibleToSplit_returnsSplit) {
    const Card dealerUpCard = cards.at(18); // 10 of Diamonds
    hand.addCard(cards.at(0)); // Ace of Clubs
    hand.addCard(cards.at(0));  // Ace of Clubs


    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    EXPECT_EQ(Move::EMove::SPLIT, move);
}

TEST_F(BasicStrategyTest, determineMove_handIneligibleToSplitSoft12_returnsStay) {
    const Card dealerUpCard = cards.at(18); // 10 of Diamonds
    Hand hand{"123", "123", "123", "123", cards.at(0)};
    hand.addCard(cards.at(0)); // Ace of Clubs


    const auto move = basicStrategy.determineMove(dealerUpCard, hand, false);

    EXPECT_EQ(Move::EMove::STAY, move);
}

TEST_F(BasicStrategyTest, determineMove_handIneligibleToSplitSoft13_returnsStay) {
    const Card dealerUpCard = cards.at(18); // 10 of Diamonds
    Hand hand{"123", "123", "123", "123", cards.at(0)};
    hand.addCard(cards.at(2)); // 2 of Diamonds


    const auto move = basicStrategy.determineMove(dealerUpCard, hand, false);

    EXPECT_EQ(Move::EMove::STAY, move);
}


TEST_P(BasicStrategySplitPairsTests, splitPairs_returnsExpectedMove) {
    const auto &[card1Index, card2Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);

    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Dealer: " + cards.at(dealerUpCardIndex).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));

    const auto move = basicStrategy.splitPairs(dealerUpCard, hand.getCards().front());

    ASSERT_EQ(expectedMove, move);
}

TEST_P(BasicStrategySplitPairsFallbackTests, determineMove_splitPairsFallsbackToHardTotals_returnsExpectedMoves) {
    const auto &[card1Index, card2Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);

    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Dealer: " + cards.at(dealerUpCardIndex).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    ASSERT_EQ(expectedMove, move);
}

TEST_P(BasicStrategyHardTotalsTests, determineMove_hardTotals_returnsExpectedMoves) {
    const auto &[card1Index, card2Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);

    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Dealer: " + cards.at(dealerUpCardIndex).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    ASSERT_EQ(expectedMove, move);
}

TEST_P(BasicStrategySoftTotalsTests, determineMove_softTotals_returnsExpectedMoves) {
    const auto &[card1Index, card2Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);

    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Dealer: " + cards.at(dealerUpCardIndex).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    ASSERT_EQ(expectedMove, move);
}

TEST_P(BasicStrategyHardTotalsThreeCardHandTests, determineMove_hardTotalsWithThreeCardsInHand_returnsExpectedMoves) {
    const auto &[card1Index, card2Index, card3Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);

    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Card 3: " + cards.at(card3Index).getDisplayValue() +
        ", Dealer: " + cards.at(dealerUpCardIndex).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));
    hand.addCard(cards.at(card3Index));

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    ASSERT_EQ(expectedMove, move);
}

TEST_P(BasicStrategySoftTotalsThreeCardHandTests, determineMove_SoftTotalsWithThreeCardsInHand_returnsExpectedMoves) {
    const auto &[card1Index, card2Index, card3Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);

    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Card 3: " + cards.at(card3Index).getDisplayValue() +
        ", Dealer: " + cards.at(dealerUpCardIndex).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));
    hand.addCard(cards.at(card3Index));

    const auto move = basicStrategy.determineMove(dealerUpCard, hand, true);

    ASSERT_EQ(expectedMove, move);
}

INSTANTIATE_TEST_SUITE_P(
    SplitPairs,
    BasicStrategySplitPairsTests,
    ::testing::Values(
        TwoCardHandValues{24, 25, 2, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 2
        TwoCardHandValues{24, 25, 4, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 3
        TwoCardHandValues{24, 25, 6, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 4
        TwoCardHandValues{24, 25, 8, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 5
        TwoCardHandValues{24, 25, 10, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 6
        TwoCardHandValues{24, 25, 12, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 7
        TwoCardHandValues{24, 25, 14, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 8
        TwoCardHandValues{24, 25, 16, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 9
        TwoCardHandValues{24, 25, 18, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer 10
        TwoCardHandValues{24, 25, 20, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer Jack
        TwoCardHandValues{24, 25, 22, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer Queen
        TwoCardHandValues{24, 25, 24, Move::EMove::DONT_SPLIT}, // Two 10s against Dealer King
        TwoCardHandValues{16, 17, 12, Move::EMove::DONT_SPLIT}, // Two 9s against Dealer 7
        TwoCardHandValues{16, 17, 18, Move::EMove::DONT_SPLIT}, // Two 9s against Dealer 10
        TwoCardHandValues{16, 17, 20, Move::EMove::DONT_SPLIT}, // Two 9s against Dealer Jack
        TwoCardHandValues{16, 17, 22, Move::EMove::DONT_SPLIT}, // Two 9s against Dealer Queen
        TwoCardHandValues{16, 17, 24, Move::EMove::DONT_SPLIT}, // Two 9s against Dealer King
        TwoCardHandValues{16, 17, 0, Move::EMove::DONT_SPLIT}, // Two 9s against Dealer Ace
        TwoCardHandValues{12, 13, 14, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer 8
        TwoCardHandValues{12, 13, 16, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer 9
        TwoCardHandValues{12, 13, 18, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer 10
        TwoCardHandValues{12, 13, 20, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer Jack
        TwoCardHandValues{12, 13, 22, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer Queen
        TwoCardHandValues{12, 13, 24, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer King
        TwoCardHandValues{12, 13, 0, Move::EMove::DONT_SPLIT}, // Two 7s against Dealer Ace
        TwoCardHandValues{10, 11, 2, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer 2
        TwoCardHandValues{10, 11, 12, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer 7
        TwoCardHandValues{10, 11, 14, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer 8
        TwoCardHandValues{10, 11, 16, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer 9
        TwoCardHandValues{10, 11, 18, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer 10
        TwoCardHandValues{10, 11, 20, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer Jack
        TwoCardHandValues{10, 11, 22, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer Queen
        TwoCardHandValues{10, 11, 24, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer King
        TwoCardHandValues{10, 11, 0, Move::EMove::DONT_SPLIT}, // Two 6s against Dealer Ace
        TwoCardHandValues{8, 9, 2, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 2
        TwoCardHandValues{8, 9, 4, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 3
        TwoCardHandValues{8, 9, 6, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 4
        TwoCardHandValues{8, 9, 8, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 5
        TwoCardHandValues{8, 9, 10, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 6
        TwoCardHandValues{8, 9, 12, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 7
        TwoCardHandValues{8, 9, 14, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 8
        TwoCardHandValues{8, 9, 16, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 9
        TwoCardHandValues{8, 9, 18, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer 10
        TwoCardHandValues{8, 9, 20, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer Jack
        TwoCardHandValues{8, 9, 22, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer Queen
        TwoCardHandValues{8, 9, 24, Move::EMove::DONT_SPLIT}, // Two 5s against Dealer King
        TwoCardHandValues{6, 7, 2, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 2
        TwoCardHandValues{6, 7, 4, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 3
        TwoCardHandValues{6, 7, 6, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 4
        TwoCardHandValues{6, 7, 8, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 5
        TwoCardHandValues{6, 7, 10, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 6
        TwoCardHandValues{6, 7, 12, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 7
        TwoCardHandValues{6, 7, 14, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 8
        TwoCardHandValues{6, 7, 16, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 9
        TwoCardHandValues{6, 7, 18, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer 10
        TwoCardHandValues{6, 7, 20, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer Jack
        TwoCardHandValues{6, 7, 22, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer Queen
        TwoCardHandValues{6, 7, 24, Move::EMove::DONT_SPLIT}, // Two 4s against Dealer King
        TwoCardHandValues{4, 5, 2, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer 2
        TwoCardHandValues{4, 5, 4, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer 3
        TwoCardHandValues{4, 5, 14, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer 8
        TwoCardHandValues{4, 5, 16, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer 9
        TwoCardHandValues{4, 5, 18, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer 10
        TwoCardHandValues{4, 5, 20, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer Jack
        TwoCardHandValues{4, 5, 22, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer Queen
        TwoCardHandValues{4, 5, 24, Move::EMove::DONT_SPLIT}, // Two 3s against Dealer King
        TwoCardHandValues{2, 3, 2, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer 2
        TwoCardHandValues{2, 3, 4, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer 3
        TwoCardHandValues{2, 3, 14, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer 8
        TwoCardHandValues{2, 3, 16, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer 9
        TwoCardHandValues{2, 3, 18, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer 10
        TwoCardHandValues{2, 3, 20, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer Jack
        TwoCardHandValues{2, 3, 22, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer Queen
        TwoCardHandValues{2, 3, 24, Move::EMove::DONT_SPLIT}, // Two 2s against Dealer King
        TwoCardHandValues{0, 1, 2, Move::EMove::SPLIT},    // Two Aces against Dealer 2
        TwoCardHandValues{0, 1, 4, Move::EMove::SPLIT},    // Two Aces against Dealer 3
        TwoCardHandValues{0, 1, 6, Move::EMove::SPLIT},    // Two Aces against Dealer 4
        TwoCardHandValues{0, 1, 8, Move::EMove::SPLIT},    // Two Aces against Dealer 5
        TwoCardHandValues{0, 1, 10, Move::EMove::SPLIT},   // Two Aces against Dealer 6
        TwoCardHandValues{0, 1, 12, Move::EMove::SPLIT},   // Two Aces against Dealer 7
        TwoCardHandValues{0, 1, 14, Move::EMove::SPLIT},   // Two Aces against Dealer 8
        TwoCardHandValues{0, 1, 16, Move::EMove::SPLIT},   // Two Aces against Dealer 9
        TwoCardHandValues{0, 1, 18, Move::EMove::SPLIT},   // Two Aces against Dealer 10
        TwoCardHandValues{0, 1, 20, Move::EMove::SPLIT},   // Two Aces against Dealer Jack
        TwoCardHandValues{0, 1, 22, Move::EMove::SPLIT},   // Two Aces against Dealer Queen
        TwoCardHandValues{0, 1, 24, Move::EMove::SPLIT},   // Two Aces against Dealer King
        TwoCardHandValues{0, 1, 0, Move::EMove::SPLIT},    // Two Aces against Dealer Ace
        TwoCardHandValues{16, 17, 2, Move::EMove::SPLIT},  // Two 9s against Dealer 2
        TwoCardHandValues{16, 17, 4, Move::EMove::SPLIT},  // Two 9s against Dealer 3
        TwoCardHandValues{16, 17, 6, Move::EMove::SPLIT},  // Two 9s against Dealer 4
        TwoCardHandValues{16, 17, 8, Move::EMove::SPLIT},  // Two 9s against Dealer 5
        TwoCardHandValues{16, 17, 10, Move::EMove::SPLIT}, // Two 9s against Dealer 6
        TwoCardHandValues{16, 17, 14, Move::EMove::SPLIT}, // Two 9s against Dealer 8
        TwoCardHandValues{16, 17, 16, Move::EMove::SPLIT}, // Two 9s against Dealer 9
        TwoCardHandValues{14, 15, 2, Move::EMove::SPLIT},  // Two 8s against Dealer 2
        TwoCardHandValues{14, 15, 4, Move::EMove::SPLIT},  // Two 8s against Dealer 3
        TwoCardHandValues{14, 15, 6, Move::EMove::SPLIT},  // Two 8s against Dealer 4
        TwoCardHandValues{14, 15, 8, Move::EMove::SPLIT},  // Two 8s against Dealer 5
        TwoCardHandValues{14, 15, 10, Move::EMove::SPLIT}, // Two 8s against Dealer 6
        TwoCardHandValues{14, 15, 12, Move::EMove::SPLIT}, // Two 8s against Dealer 7
        TwoCardHandValues{14, 15, 14, Move::EMove::SPLIT}, // Two 8s against Dealer 8
        TwoCardHandValues{14, 15, 16, Move::EMove::SPLIT}, // Two 8s against Dealer 9
        TwoCardHandValues{14, 15, 18, Move::EMove::SPLIT}, // Two 8s against Dealer 10
        TwoCardHandValues{14, 15, 20, Move::EMove::SPLIT}, // Two 8s against Dealer Jack
        TwoCardHandValues{14, 15, 22, Move::EMove::SPLIT}, // Two 8s against Dealer Queen
        TwoCardHandValues{14, 15, 24, Move::EMove::SPLIT}, // Two 8s against Dealer King
        TwoCardHandValues{14, 15, 0, Move::EMove::SPLIT},  // Two 8s against Dealer Ace
        TwoCardHandValues{12, 13, 2, Move::EMove::SPLIT},  // Two 7s against Dealer 2
        TwoCardHandValues{12, 13, 4, Move::EMove::SPLIT},  // Two 7s against Dealer 3
        TwoCardHandValues{12, 13, 6, Move::EMove::SPLIT},  // Two 7s against Dealer 4
        TwoCardHandValues{12, 13, 8, Move::EMove::SPLIT},  // Two 7s against Dealer 5
        TwoCardHandValues{12, 13, 10, Move::EMove::SPLIT}, // Two 7s against Dealer 6
        TwoCardHandValues{12, 13, 12, Move::EMove::SPLIT}, // Two 7s Dealer 7
        TwoCardHandValues{10, 11, 4, Move::EMove::SPLIT},  // Two 6s against Dealer 3
        TwoCardHandValues{10, 11, 6, Move::EMove::SPLIT},  // Two 6s against Dealer 4
        TwoCardHandValues{10, 11, 8, Move::EMove::SPLIT},  // Two 6s against Dealer 5
        TwoCardHandValues{10, 11, 10, Move::EMove::SPLIT}, // Two 6s against Dealer 6
        TwoCardHandValues{4, 5, 6, Move::EMove::SPLIT},    // Two 3s against Dealer 4
        TwoCardHandValues{4, 5, 8, Move::EMove::SPLIT},    // Two 3s against Dealer 5
        TwoCardHandValues{4, 5, 10, Move::EMove::SPLIT},   // Two 3s against Dealer 6
        TwoCardHandValues{4, 5, 12, Move::EMove::SPLIT},   // Two 3s against Dealer 7
        TwoCardHandValues{2, 3, 6, Move::EMove::SPLIT},    // Two 2s against Dealer 4
        TwoCardHandValues{2, 3, 8, Move::EMove::SPLIT},    // Two 2s against Dealer 5
        TwoCardHandValues{2, 3, 10, Move::EMove::SPLIT},   // Two 2s against Dealer 6
        TwoCardHandValues{2, 3, 12, Move::EMove::SPLIT}    // Two 2s against Dealer 7
    )
);

INSTANTIATE_TEST_SUITE_P(
    SplitPairsFallback,
    BasicStrategySplitPairsFallbackTests,
    ::testing::Values(
        TwoCardHandValues{24, 25, 2, Move::EMove::STAY}, // Two 10s against Dealer 2
        TwoCardHandValues{24, 25, 4, Move::EMove::STAY}, // Two 10s against Dealer 3
        TwoCardHandValues{24, 25, 6, Move::EMove::STAY}, // Two 10s against Dealer 4
        TwoCardHandValues{24, 25, 8, Move::EMove::STAY}, // Two 10s against Dealer 5
        TwoCardHandValues{24, 25, 10, Move::EMove::STAY}, // Two 10s against Dealer 6
        TwoCardHandValues{24, 25, 12, Move::EMove::STAY}, // Two 10s against Dealer 7
        TwoCardHandValues{24, 25, 14, Move::EMove::STAY}, // Two 10s against Dealer 8
        TwoCardHandValues{24, 25, 16, Move::EMove::STAY}, // Two 10s against Dealer 9
        TwoCardHandValues{24, 25, 18, Move::EMove::STAY}, // Two 10s against Dealer 10
        TwoCardHandValues{24, 25, 20, Move::EMove::STAY}, // Two 10s against Dealer Jack
        TwoCardHandValues{24, 25, 22, Move::EMove::STAY}, // Two 10s against Dealer Queen
        TwoCardHandValues{24, 25, 24, Move::EMove::STAY}, // Two 10s against Dealer King
        TwoCardHandValues{16, 17, 12, Move::EMove::STAY}, // Two 9s against Dealer 7
        TwoCardHandValues{16, 17, 18, Move::EMove::STAY}, // Two 9s against Dealer 10
        TwoCardHandValues{16, 17, 20, Move::EMove::STAY}, // Two 9s against Dealer Jack
        TwoCardHandValues{16, 17, 22, Move::EMove::STAY}, // Two 9s against Dealer Queen
        TwoCardHandValues{16, 17, 24, Move::EMove::STAY}, // Two 9s against Dealer King
        TwoCardHandValues{16, 17, 0, Move::EMove::STAY}, // Two 9s against Dealer Ace
        TwoCardHandValues{12, 13, 14, Move::EMove::HIT}, // Two 7s against Dealer 8
        TwoCardHandValues{12, 13, 16, Move::EMove::HIT}, // Two 7s against Dealer 9
        TwoCardHandValues{12, 13, 18, Move::EMove::HIT}, // Two 7s against Dealer 10
        TwoCardHandValues{12, 13, 20, Move::EMove::HIT}, // Two 7s against Dealer Jack
        TwoCardHandValues{12, 13, 22, Move::EMove::HIT}, // Two 7s against Dealer Queen
        TwoCardHandValues{12, 13, 24, Move::EMove::HIT}, // Two 7s against Dealer King
        TwoCardHandValues{12, 13, 0, Move::EMove::HIT}, // Two 7s against Dealer Ace
        TwoCardHandValues{10, 11, 2, Move::EMove::HIT}, // Two 6s against Dealer 2
        TwoCardHandValues{10, 11, 12, Move::EMove::HIT}, // Two 6s against Dealer 7
        TwoCardHandValues{10, 11, 14, Move::EMove::HIT}, // Two 6s against Dealer 8
        TwoCardHandValues{10, 11, 16, Move::EMove::HIT}, // Two 6s against Dealer 9
        TwoCardHandValues{10, 11, 18, Move::EMove::HIT}, // Two 6s against Dealer 10
        TwoCardHandValues{10, 11, 20, Move::EMove::HIT}, // Two 6s against Dealer Jack
        TwoCardHandValues{10, 11, 22, Move::EMove::HIT}, // Two 6s against Dealer Queen
        TwoCardHandValues{10, 11, 24, Move::EMove::HIT}, // Two 6s against Dealer King
        TwoCardHandValues{10, 11, 0, Move::EMove::HIT}, // Two 6s against Dealer Ace
        TwoCardHandValues{8, 9, 2, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 2
        TwoCardHandValues{8, 9, 4, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 3
        TwoCardHandValues{8, 9, 6, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 4
        TwoCardHandValues{8, 9, 8, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 5
        TwoCardHandValues{8, 9, 10, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 6
        TwoCardHandValues{8, 9, 12, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 7
        TwoCardHandValues{8, 9, 14, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 8
        TwoCardHandValues{8, 9, 16, Move::EMove::DOUBLE_DOWN}, // Two 5s against Dealer 9
        TwoCardHandValues{8, 9, 18, Move::EMove::HIT}, // Two 5s against Dealer 10
        TwoCardHandValues{8, 9, 20, Move::EMove::HIT}, // Two 5s against Dealer Jack
        TwoCardHandValues{8, 9, 22, Move::EMove::HIT}, // Two 5s against Dealer Queen
        TwoCardHandValues{8, 9, 24, Move::EMove::HIT}, // Two 5s against Dealer King
        TwoCardHandValues{6, 7, 2, Move::EMove::HIT}, // Two 4s against Dealer 2
        TwoCardHandValues{6, 7, 4, Move::EMove::HIT}, // Two 4s against Dealer 3
        TwoCardHandValues{6, 7, 6, Move::EMove::HIT}, // Two 4s against Dealer 4
        TwoCardHandValues{6, 7, 8, Move::EMove::HIT}, // Two 4s against Dealer 5
        TwoCardHandValues{6, 7, 10, Move::EMove::HIT}, // Two 4s against Dealer 6
        TwoCardHandValues{6, 7, 12, Move::EMove::HIT}, // Two 4s against Dealer 7
        TwoCardHandValues{6, 7, 14, Move::EMove::HIT}, // Two 4s against Dealer 8
        TwoCardHandValues{6, 7, 16, Move::EMove::HIT}, // Two 4s against Dealer 9
        TwoCardHandValues{6, 7, 18, Move::EMove::HIT}, // Two 4s against Dealer 10
        TwoCardHandValues{6, 7, 20, Move::EMove::HIT}, // Two 4s against Dealer Jack
        TwoCardHandValues{6, 7, 22, Move::EMove::HIT}, // Two 4s against Dealer Queen
        TwoCardHandValues{6, 7, 24, Move::EMove::HIT}, // Two 4s against Dealer King
        TwoCardHandValues{4, 5, 2, Move::EMove::HIT}, // Two 3s against Dealer 2
        TwoCardHandValues{4, 5, 4, Move::EMove::HIT}, // Two 3s against Dealer 3
        TwoCardHandValues{4, 5, 14, Move::EMove::HIT}, // Two 3s against Dealer 8
        TwoCardHandValues{4, 5, 16, Move::EMove::HIT}, // Two 3s against Dealer 9
        TwoCardHandValues{4, 5, 18, Move::EMove::HIT}, // Two 3s against Dealer 10
        TwoCardHandValues{4, 5, 20, Move::EMove::HIT}, // Two 3s against Dealer Jack
        TwoCardHandValues{4, 5, 22, Move::EMove::HIT}, // Two 3s against Dealer Queen
        TwoCardHandValues{4, 5, 24, Move::EMove::HIT}, // Two 3s against Dealer King
        TwoCardHandValues{2, 3, 2, Move::EMove::HIT}, // Two 2s against Dealer 2
        TwoCardHandValues{2, 3, 4, Move::EMove::HIT}, // Two 2s against Dealer 3
        TwoCardHandValues{2, 3, 14, Move::EMove::HIT}, // Two 2s against Dealer 8
        TwoCardHandValues{2, 3, 16, Move::EMove::HIT}, // Two 2s against Dealer 9
        TwoCardHandValues{2, 3, 18, Move::EMove::HIT}, // Two 2s against Dealer 10
        TwoCardHandValues{2, 3, 20, Move::EMove::HIT}, // Two 2s against Dealer Jack
        TwoCardHandValues{2, 3, 22, Move::EMove::HIT}, // Two 2s against Dealer Queen
        TwoCardHandValues{2, 3, 24, Move::EMove::HIT} // Two 2s against Dealer King
    )
);

INSTANTIATE_TEST_SUITE_P(
    HardTotals,
    BasicStrategyHardTotalsTests,
    ::testing::Values(
        TwoCardHandValues{10, 2, 2, Move::EMove::HIT}, // 6 and 2 against Dealer 2
        TwoCardHandValues{10, 2, 4, Move::EMove::HIT}, // 6 and 2 against Dealer 3
        TwoCardHandValues{10, 2, 6, Move::EMove::HIT}, // 6 and 2 against Dealer 4
        TwoCardHandValues{10, 2, 8, Move::EMove::HIT}, // 6 and 2 against Dealer 5
        TwoCardHandValues{10, 2, 10, Move::EMove::HIT}, // 6 and 2 against Dealer 6
        TwoCardHandValues{10, 2, 12, Move::EMove::HIT}, // 6 and 2 against Dealer 7
        TwoCardHandValues{10, 2, 14, Move::EMove::HIT}, // 6 and 2 against Dealer 8
        TwoCardHandValues{10, 2, 16, Move::EMove::HIT}, // 6 and 2 against Dealer 9
        TwoCardHandValues{10, 2, 18, Move::EMove::HIT}, // 6 and 2 against Dealer 10
        TwoCardHandValues{10, 2, 20, Move::EMove::HIT}, // 6 and 2 against Dealer Jack
        TwoCardHandValues{10, 2, 22, Move::EMove::HIT}, // 6 and 2 against Dealer Queen
        TwoCardHandValues{10, 2, 24, Move::EMove::HIT}, // 6 and 2 against Dealer King
        TwoCardHandValues{10, 2, 0, Move::EMove::HIT}, // 6 and 3 against Dealer Ace
        TwoCardHandValues{10, 4, 2, Move::EMove::HIT}, // 6 and 3 against Dealer 2
        TwoCardHandValues{10, 4, 4, Move::EMove::DOUBLE_DOWN}, // 6 and 3 against Dealer 3
        TwoCardHandValues{10, 4, 6, Move::EMove::DOUBLE_DOWN}, // 6 and 3 against Dealer 4
        TwoCardHandValues{10, 4, 8, Move::EMove::DOUBLE_DOWN}, // 6 and 3 against Dealer 5
        TwoCardHandValues{10, 4, 10, Move::EMove::DOUBLE_DOWN}, // 6 and 3 against Dealer 6
        TwoCardHandValues{10, 4, 12, Move::EMove::HIT}, // 6 and 3 against Dealer 7
        TwoCardHandValues{10, 4, 14, Move::EMove::HIT}, // 6 and 3 against Dealer 8
        TwoCardHandValues{10, 4, 16, Move::EMove::HIT}, // 6 and 3 against Dealer 9
        TwoCardHandValues{10, 4, 18, Move::EMove::HIT}, // 6 and 3 against Dealer 10
        TwoCardHandValues{10, 4, 20, Move::EMove::HIT}, // 6 and 3 against Dealer Jack
        TwoCardHandValues{10, 4, 22, Move::EMove::HIT}, // 6 and 3 against Dealer Queen
        TwoCardHandValues{10, 4, 24, Move::EMove::HIT}, // 6 and 3 against Dealer King
        TwoCardHandValues{10, 4, 0, Move::EMove::HIT}, // 6 and 3 against Dealer Ace
        TwoCardHandValues{10, 6, 2, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 2
        TwoCardHandValues{10, 6, 4, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 3
        TwoCardHandValues{10, 6, 6, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 4
        TwoCardHandValues{10, 6, 8, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 5
        TwoCardHandValues{10, 6, 10, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 6
        TwoCardHandValues{10, 6, 12, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 7
        TwoCardHandValues{10, 6, 14, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 8
        TwoCardHandValues{10, 6, 16, Move::EMove::DOUBLE_DOWN}, // 6 and 4 against Dealer 9
        TwoCardHandValues{10, 6, 18, Move::EMove::HIT}, // 6 and 4 against Dealer 10
        TwoCardHandValues{10, 6, 20, Move::EMove::HIT}, // 6 and 4 against Dealer Jack
        TwoCardHandValues{10, 6, 22, Move::EMove::HIT}, // 6 and 4 against Dealer Queen
        TwoCardHandValues{10, 6, 24, Move::EMove::HIT}, // 6 and 4 against Dealer King
        TwoCardHandValues{10, 6, 0, Move::EMove::HIT}, // 6 and 4 against Dealer Ace
        TwoCardHandValues{14, 4, 2, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 2
        TwoCardHandValues{14, 4, 4, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 3
        TwoCardHandValues{14, 4, 6, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 4
        TwoCardHandValues{14, 4, 8, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 5
        TwoCardHandValues{14, 4, 10, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 6
        TwoCardHandValues{14, 4, 12, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 7
        TwoCardHandValues{14, 4, 14, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 8
        TwoCardHandValues{14, 4, 16, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 9
        TwoCardHandValues{14, 4, 18, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer 10
        TwoCardHandValues{14, 4, 20, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer Jack
        TwoCardHandValues{14, 4, 22, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer Queen
        TwoCardHandValues{14, 4, 24, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer King
        TwoCardHandValues{14, 4, 0, Move::EMove::DOUBLE_DOWN}, // 8 and 3 against Dealer Ace
        TwoCardHandValues{18, 2, 2, Move::EMove::HIT}, // 10 and 2 against Dealer 2
        TwoCardHandValues{18, 2, 4, Move::EMove::HIT}, // 10 and 2 against Dealer 3
        TwoCardHandValues{18, 2, 6, Move::EMove::STAY}, // 10 and 2 against Dealer 4
        TwoCardHandValues{18, 2, 8, Move::EMove::STAY}, // 10 and 2 against Dealer 5
        TwoCardHandValues{18, 2, 10, Move::EMove::STAY}, // 10 and 2 against Dealer 6
        TwoCardHandValues{18, 2, 12, Move::EMove::HIT}, // 10 and 2 against Dealer 7
        TwoCardHandValues{18, 2, 14, Move::EMove::HIT}, // 10 and 2 against Dealer 8
        TwoCardHandValues{18, 2, 16, Move::EMove::HIT}, // 10 and 2 against Dealer 9
        TwoCardHandValues{18, 2, 18, Move::EMove::HIT}, // 10 and 2 against Dealer 10
        TwoCardHandValues{18, 2, 20, Move::EMove::HIT}, // 10 and 2 against Dealer Jack
        TwoCardHandValues{18, 2, 22, Move::EMove::HIT}, // 10 and 2 against Dealer Queen
        TwoCardHandValues{18, 2, 24, Move::EMove::HIT}, // 10 and 2 against Dealer King
        TwoCardHandValues{18, 2, 0, Move::EMove::HIT}, // 10 and 2 against Dealer Ace
        TwoCardHandValues{18, 4, 2, Move::EMove::STAY}, // 10 and 3 against Dealer 2
        TwoCardHandValues{18, 4, 4, Move::EMove::STAY}, // 10 and 3 against Dealer 3
        TwoCardHandValues{18, 4, 6, Move::EMove::STAY}, // 10 and 3 against Dealer 4
        TwoCardHandValues{18, 4, 8, Move::EMove::STAY}, // 10 and 3 against Dealer 5
        TwoCardHandValues{18, 4, 10, Move::EMove::STAY}, // 10 and 3 against Dealer 6
        TwoCardHandValues{18, 4, 12, Move::EMove::HIT}, // 10 and 3 against Dealer 7
        TwoCardHandValues{18, 4, 14, Move::EMove::HIT}, // 10 and 3 against Dealer 8
        TwoCardHandValues{18, 4, 16, Move::EMove::HIT}, // 10 and 3 against Dealer 9
        TwoCardHandValues{18, 4, 18, Move::EMove::HIT}, // 10 and 3 against Dealer 10
        TwoCardHandValues{18, 4, 20, Move::EMove::HIT}, // 10 and 3 against Dealer Jack
        TwoCardHandValues{18, 4, 22, Move::EMove::HIT}, // 10 and 3 against Dealer Queen
        TwoCardHandValues{18, 4, 24, Move::EMove::HIT}, // 10 and 3 against Dealer King
        TwoCardHandValues{18, 4, 0, Move::EMove::HIT}, // 10 and 3 against Dealer Ace
        TwoCardHandValues{18, 6, 2, Move::EMove::STAY}, // 10 and 4 against Dealer 2
        TwoCardHandValues{18, 6, 4, Move::EMove::STAY}, // 10 and 4 against Dealer 3
        TwoCardHandValues{18, 6, 6, Move::EMove::STAY}, // 10 and 4 against Dealer 4
        TwoCardHandValues{18, 6, 8, Move::EMove::STAY}, // 10 and 4 against Dealer 5
        TwoCardHandValues{18, 6, 10, Move::EMove::STAY}, // 10 and 4 against Dealer 6
        TwoCardHandValues{18, 6, 12, Move::EMove::HIT}, // 10 and 4 against Dealer 7
        TwoCardHandValues{18, 6, 14, Move::EMove::HIT}, // 10 and 4 against Dealer 8
        TwoCardHandValues{18, 6, 16, Move::EMove::HIT}, // 10 and 4 against Dealer 9
        TwoCardHandValues{18, 6, 18, Move::EMove::HIT}, // 10 and 4 against Dealer 10
        TwoCardHandValues{18, 6, 20, Move::EMove::HIT}, // 10 and 4 against Dealer Jack
        TwoCardHandValues{18, 6, 22, Move::EMove::HIT}, // 10 and 4 against Dealer Queen
        TwoCardHandValues{18, 6, 24, Move::EMove::HIT}, // 10 and 4 against Dealer King
        TwoCardHandValues{18, 6, 0, Move::EMove::HIT}, // 10 and 4 against Dealer Ace
        TwoCardHandValues{18, 8, 2, Move::EMove::STAY}, // 10 and 5 against Dealer 2
        TwoCardHandValues{18, 8, 4, Move::EMove::STAY}, // 10 and 5 against Dealer 3
        TwoCardHandValues{18, 8, 6, Move::EMove::STAY}, // 10 and 5 against Dealer 4
        TwoCardHandValues{18, 8, 8, Move::EMove::STAY}, // 10 and 5 against Dealer 5
        TwoCardHandValues{18, 8, 10, Move::EMove::STAY}, // 10 and 5 against Dealer 6
        TwoCardHandValues{18, 8, 12, Move::EMove::HIT}, // 10 and 5 against Dealer 7
        TwoCardHandValues{18, 8, 14, Move::EMove::HIT}, // 10 and 5 against Dealer 8
        TwoCardHandValues{18, 8, 16, Move::EMove::HIT}, // 10 and 5 against Dealer 9
        TwoCardHandValues{18, 8, 18, Move::EMove::HIT}, // 10 and 5 against Dealer 10
        TwoCardHandValues{18, 8, 20, Move::EMove::HIT}, // 10 and 5 against Dealer Jack
        TwoCardHandValues{18, 8, 22, Move::EMove::HIT}, // 10 and 5 against Dealer Queen
        TwoCardHandValues{18, 8, 24, Move::EMove::HIT}, // 10 and 5 against Dealer King
        TwoCardHandValues{18, 8, 0, Move::EMove::HIT}, // 10 and 5 against Dealer Ace
        TwoCardHandValues{18, 10, 2, Move::EMove::STAY}, // 10 and 6 against Dealer 2
        TwoCardHandValues{18, 10, 4, Move::EMove::STAY}, // 10 and 6 against Dealer 3
        TwoCardHandValues{18, 10, 6, Move::EMove::STAY}, // 10 and 6 against Dealer 4
        TwoCardHandValues{18, 10, 8, Move::EMove::STAY}, // 10 and 6 against Dealer 5
        TwoCardHandValues{18, 10, 10, Move::EMove::STAY}, // 10 and 6 against Dealer 6
        TwoCardHandValues{18, 10, 12, Move::EMove::HIT}, // 10 and 6 against Dealer 7
        TwoCardHandValues{18, 10, 14, Move::EMove::HIT}, // 10 and 6 against Dealer 8
        TwoCardHandValues{18, 10, 16, Move::EMove::HIT}, // 10 and 6 against Dealer 9
        TwoCardHandValues{18, 10, 18, Move::EMove::HIT}, // 10 and 6 against Dealer 10
        TwoCardHandValues{18, 10, 20, Move::EMove::HIT}, // 10 and 6 against Dealer Jack
        TwoCardHandValues{18, 10, 22, Move::EMove::HIT}, // 10 and 6 against Dealer Queen
        TwoCardHandValues{18, 10, 24, Move::EMove::HIT}, // 10 and 6 against Dealer King
        TwoCardHandValues{18, 10, 0, Move::EMove::HIT}, // 10 and 6 against Dealer Ace
        TwoCardHandValues{18, 12, 2, Move::EMove::STAY}, // 10 and 7 against Dealer 2
        TwoCardHandValues{18, 12, 4, Move::EMove::STAY}, // 10 and 7 against Dealer 3
        TwoCardHandValues{18, 12, 6, Move::EMove::STAY}, // 10 and 7 against Dealer 4
        TwoCardHandValues{18, 12, 8, Move::EMove::STAY}, // 10 and 7 against Dealer 5
        TwoCardHandValues{18, 12, 10, Move::EMove::STAY}, // 10 and 7 against Dealer 6
        TwoCardHandValues{18, 12, 12, Move::EMove::STAY}, // 10 and 7 against Dealer 7
        TwoCardHandValues{18, 12, 14, Move::EMove::STAY}, // 10 and 7 against Dealer 8
        TwoCardHandValues{18, 12, 16, Move::EMove::STAY}, // 10 and 7 against Dealer 9
        TwoCardHandValues{18, 12, 18, Move::EMove::STAY}, // 10 and 7 against Dealer 10
        TwoCardHandValues{18, 12, 20, Move::EMove::STAY}, // 10 and 7 against Dealer Jack
        TwoCardHandValues{18, 12, 22, Move::EMove::STAY}, // 10 and 7 against Dealer Queen
        TwoCardHandValues{18, 12, 24, Move::EMove::STAY}, // 10 and 7 against Dealer King
        TwoCardHandValues{18, 12, 0, Move::EMove::STAY} // 10 and 7 against Dealer Ace
    )
);

INSTANTIATE_TEST_SUITE_P(
    SoftTotals,
    BasicStrategySoftTotalsTests,
    ::testing::Values(
        TwoCardHandValues{0, 16, 2, Move::EMove::STAY},  // Soft 20 against Dealer 2
        TwoCardHandValues{0, 16, 4, Move::EMove::STAY},  // Soft 20 against Dealer 3
        TwoCardHandValues{0, 16, 6, Move::EMove::STAY},  // Soft 20 against Dealer 4
        TwoCardHandValues{0, 16, 8, Move::EMove::STAY},  // Soft 20 against Dealer 5
        TwoCardHandValues{0, 16, 10, Move::EMove::STAY}, // Soft 20 against Dealer 6
        TwoCardHandValues{0, 16, 12, Move::EMove::STAY}, // Soft 20 against Dealer 7
        TwoCardHandValues{0, 16, 14, Move::EMove::STAY}, // Soft 20 against Dealer 8
        TwoCardHandValues{0, 16, 16, Move::EMove::STAY}, // Soft 20 against Dealer 9
        TwoCardHandValues{0, 16, 18, Move::EMove::STAY}, // Soft 20 against Dealer 10
        TwoCardHandValues{0, 16, 20, Move::EMove::STAY}, // Soft 20 against Dealer Jack
        TwoCardHandValues{0, 16, 22, Move::EMove::STAY}, // Soft 20 against Dealer Queen
        TwoCardHandValues{0, 16, 24, Move::EMove::STAY}, // Soft 20 against Dealer King
        TwoCardHandValues{0, 16, 0, Move::EMove::STAY},  // Soft 20 against Dealer Ace
        TwoCardHandValues{0, 14, 2, Move::EMove::STAY},  // Soft 19 against Dealer 2
        TwoCardHandValues{0, 14, 4, Move::EMove::STAY},  // Soft 19 against Dealer 3
        TwoCardHandValues{0, 14, 6, Move::EMove::STAY},  // Soft 19 against Dealer 4
        TwoCardHandValues{0, 14, 8, Move::EMove::STAY},  // Soft 19 against Dealer 5
        TwoCardHandValues{0, 14, 10, Move::EMove::DOUBLE_DOWN}, // Soft 19 against Dealer 6
        TwoCardHandValues{0, 14, 12, Move::EMove::STAY}, // Soft 19 against Dealer 7
        TwoCardHandValues{0, 14, 14, Move::EMove::STAY}, // Soft 19 against Dealer 8
        TwoCardHandValues{0, 14, 16, Move::EMove::STAY}, // Soft 19 against Dealer 9
        TwoCardHandValues{0, 14, 18, Move::EMove::STAY}, // Soft 19 against Dealer 10
        TwoCardHandValues{0, 14, 20, Move::EMove::STAY}, // Soft 19 against Dealer Jack
        TwoCardHandValues{0, 14, 22, Move::EMove::STAY}, // Soft 19 against Dealer Queen
        TwoCardHandValues{0, 14, 24, Move::EMove::STAY}, // Soft 19 against Dealer King
        TwoCardHandValues{0, 14, 0, Move::EMove::STAY},  // Soft 19 against Dealer Ace
        TwoCardHandValues{0, 12, 2, Move::EMove::DOUBLE_DOWN},  // Soft 18 against Dealer 2
        TwoCardHandValues{0, 12, 4, Move::EMove::DOUBLE_DOWN},  // Soft 18 against Dealer 3
        TwoCardHandValues{0, 12, 6, Move::EMove::DOUBLE_DOWN},  // Soft 18 against Dealer 4
        TwoCardHandValues{0, 12, 8, Move::EMove::DOUBLE_DOWN},  // Soft 18 against Dealer 5
        TwoCardHandValues{0, 12, 10, Move::EMove::DOUBLE_DOWN}, // Soft 18 against Dealer 6
        TwoCardHandValues{0, 12, 12, Move::EMove::STAY}, // Soft 18 against Dealer 7
        TwoCardHandValues{0, 12, 14, Move::EMove::STAY}, // Soft 18 against Dealer 8
        TwoCardHandValues{0, 12, 16, Move::EMove::HIT}, // Soft 18 against Dealer 9
        TwoCardHandValues{0, 12, 18, Move::EMove::HIT}, // Soft 18 against Dealer 10
        TwoCardHandValues{0, 12, 20, Move::EMove::HIT}, // Soft 18 against Dealer Jack
        TwoCardHandValues{0, 12, 22, Move::EMove::HIT}, // Soft 18 against Dealer Queen
        TwoCardHandValues{0, 12, 24, Move::EMove::HIT}, // Soft 18 against Dealer King
        TwoCardHandValues{0, 12, 0, Move::EMove::HIT},  // Soft 18 against Dealer Ace
        TwoCardHandValues{0, 10, 2, Move::EMove::HIT},  // Soft 17 against Dealer 2
        TwoCardHandValues{0, 10, 4, Move::EMove::DOUBLE_DOWN},  // Soft 17 against Dealer 3
        TwoCardHandValues{0, 10, 6, Move::EMove::DOUBLE_DOWN},  // Soft 17 against Dealer 4
        TwoCardHandValues{0, 10, 8, Move::EMove::DOUBLE_DOWN},  // Soft 17 against Dealer 5
        TwoCardHandValues{0, 10, 10, Move::EMove::DOUBLE_DOWN}, // Soft 17 against Dealer 6
        TwoCardHandValues{0, 10, 12, Move::EMove::HIT}, // Soft 17 against Dealer 7
        TwoCardHandValues{0, 10, 14, Move::EMove::HIT}, // Soft 17 against Dealer 8
        TwoCardHandValues{0, 10, 16, Move::EMove::HIT}, // Soft 17 against Dealer 9
        TwoCardHandValues{0, 10, 18, Move::EMove::HIT}, // Soft 17 against Dealer 10
        TwoCardHandValues{0, 10, 20, Move::EMove::HIT}, // Soft 17 against Dealer Jack
        TwoCardHandValues{0, 10, 22, Move::EMove::HIT}, // Soft 17 against Dealer Queen
        TwoCardHandValues{0, 10, 24, Move::EMove::HIT}, // Soft 17 against Dealer King
        TwoCardHandValues{0, 10, 0, Move::EMove::HIT},  // Soft 17 against Dealer Ace
        TwoCardHandValues{0, 8, 2, Move::EMove::HIT},  // Soft 16 against Dealer 2
        TwoCardHandValues{0, 8, 4, Move::EMove::HIT},  // Soft 16 against Dealer 3
        TwoCardHandValues{0, 8, 6, Move::EMove::DOUBLE_DOWN},  // Soft 16 against Dealer 4
        TwoCardHandValues{0, 8, 8, Move::EMove::DOUBLE_DOWN},  // Soft 16 against Dealer 5
        TwoCardHandValues{0, 8, 10, Move::EMove::DOUBLE_DOWN}, // Soft 16 against Dealer 6
        TwoCardHandValues{0, 8, 12, Move::EMove::HIT}, // Soft 16 against Dealer 7
        TwoCardHandValues{0, 8, 14, Move::EMove::HIT}, // Soft 16 against Dealer 8
        TwoCardHandValues{0, 8, 16, Move::EMove::HIT}, // Soft 16 against Dealer 9
        TwoCardHandValues{0, 8, 18, Move::EMove::HIT}, // Soft 16 against Dealer 10
        TwoCardHandValues{0, 8, 20, Move::EMove::HIT}, // Soft 16 against Dealer Jack
        TwoCardHandValues{0, 8, 22, Move::EMove::HIT}, // Soft 16 against Dealer Queen
        TwoCardHandValues{0, 8, 24, Move::EMove::HIT}, // Soft 16 against Dealer King
        TwoCardHandValues{0, 8, 0, Move::EMove::HIT},  // Soft 16 against Dealer Ace
        TwoCardHandValues{0, 6, 2, Move::EMove::HIT},  // Soft 15 against Dealer 2
        TwoCardHandValues{0, 6, 4, Move::EMove::HIT},  // Soft 15 against Dealer 3
        TwoCardHandValues{0, 6, 6, Move::EMove::DOUBLE_DOWN},  // Soft 15 against Dealer 4
        TwoCardHandValues{0, 6, 8, Move::EMove::DOUBLE_DOWN},  // Soft 15 against Dealer 5
        TwoCardHandValues{0, 6, 10, Move::EMove::DOUBLE_DOWN}, // Soft 15 against Dealer 6
        TwoCardHandValues{0, 6, 12, Move::EMove::HIT}, // Soft 15 against Dealer 7
        TwoCardHandValues{0, 6, 14, Move::EMove::HIT}, // Soft 15 against Dealer 8
        TwoCardHandValues{0, 6, 16, Move::EMove::HIT}, // Soft 15 against Dealer 9
        TwoCardHandValues{0, 6, 18, Move::EMove::HIT}, // Soft 15 against Dealer 10
        TwoCardHandValues{0, 6, 20, Move::EMove::HIT}, // Soft 15 against Dealer Jack
        TwoCardHandValues{0, 6, 22, Move::EMove::HIT}, // Soft 15 against Dealer Queen
        TwoCardHandValues{0, 6, 24, Move::EMove::HIT}, // Soft 15 against Dealer King
        TwoCardHandValues{0, 6, 0, Move::EMove::HIT},  // Soft 15 against Dealer Ace
        TwoCardHandValues{0, 4, 2, Move::EMove::HIT},  // Soft 14 against Dealer 2
        TwoCardHandValues{0, 4, 4, Move::EMove::HIT},  // Soft 14 against Dealer 3
        TwoCardHandValues{0, 4, 6, Move::EMove::HIT},  // Soft 14 against Dealer 4
        TwoCardHandValues{0, 4, 8, Move::EMove::DOUBLE_DOWN},  // Soft 14 against Dealer 5
        TwoCardHandValues{0, 4, 10, Move::EMove::DOUBLE_DOWN}, // Soft 14 against Dealer 6
        TwoCardHandValues{0, 4, 12, Move::EMove::HIT}, // Soft 14 against Dealer 7
        TwoCardHandValues{0, 4, 14, Move::EMove::HIT}, // Soft 14 against Dealer 8
        TwoCardHandValues{0, 4, 16, Move::EMove::HIT}, // Soft 14 against Dealer 9
        TwoCardHandValues{0, 4, 18, Move::EMove::HIT}, // Soft 14 against Dealer 10
        TwoCardHandValues{0, 4, 20, Move::EMove::HIT}, // Soft 14 against Dealer Jack
        TwoCardHandValues{0, 4, 22, Move::EMove::HIT}, // Soft 14 against Dealer Queen
        TwoCardHandValues{0, 4, 24, Move::EMove::HIT}, // Soft 14 against Dealer King
        TwoCardHandValues{0, 4, 0, Move::EMove::HIT},  // Soft 14 against Dealer Ace
        TwoCardHandValues{0, 2, 2, Move::EMove::HIT},  // Soft 13 against Dealer 2
        TwoCardHandValues{0, 2, 4, Move::EMove::HIT},  // Soft 13 against Dealer 3
        TwoCardHandValues{0, 2, 6, Move::EMove::HIT},  // Soft 13 against Dealer 4
        TwoCardHandValues{0, 2, 8, Move::EMove::DOUBLE_DOWN},  // Soft 13 against Dealer 5
        TwoCardHandValues{0, 2, 10, Move::EMove::DOUBLE_DOWN}, // Soft 13 against Dealer 6
        TwoCardHandValues{0, 2, 12, Move::EMove::HIT}, // Soft 13 against Dealer 7
        TwoCardHandValues{0, 2, 14, Move::EMove::HIT}, // Soft 13 against Dealer 8
        TwoCardHandValues{0, 2, 16, Move::EMove::HIT}, // Soft 13 against Dealer 9
        TwoCardHandValues{0, 2, 18, Move::EMove::HIT}, // Soft 13 against Dealer 10
        TwoCardHandValues{0, 2, 20, Move::EMove::HIT}, // Soft 13 against Dealer Jack
        TwoCardHandValues{0, 2, 22, Move::EMove::HIT}, // Soft 13 against Dealer Queen
        TwoCardHandValues{0, 2, 24, Move::EMove::HIT}, // Soft 13 against Dealer King
        TwoCardHandValues{0, 2, 0, Move::EMove::HIT}  // Soft 13 against Dealer Ace
    )
);

INSTANTIATE_TEST_SUITE_P(
    ThreeCardHardTotals,
    BasicStrategyHardTotalsThreeCardHandTests,
    ::testing::Values(
        ThreeCardHandValues{0, 4, 16, 6, Move::EMove::STAY}, // Hard 13 against Dealer 4
        ThreeCardHandValues{0, 8, 24, 4, Move::EMove::STAY}, // Hard 16 against Dealer 3
        ThreeCardHandValues{2, 4, 6, 10, Move::EMove::HIT} // Hard 9 against Dealer 6
    )
);

INSTANTIATE_TEST_SUITE_P(
    ThreeCardSoftTotals,
    BasicStrategySoftTotalsThreeCardHandTests,
    ::testing::Values(
        ThreeCardHandValues{0, 0, 8, 10, Move::EMove::HIT}, // Soft 17 against Dealer 6
        ThreeCardHandValues{6, 5, 0, 10, Move::EMove::STAY}, // Soft 18 against Dealer 6
        ThreeCardHandValues{0, 14, 2, 10, Move::EMove::STAY} // Soft 21 against Dealer 6
    )
);