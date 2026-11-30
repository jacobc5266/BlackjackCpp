//
// Created by Jacob Candelaria on 11/23/26.
//

#include <gtest/gtest.h>
#include "model/Hand.h"
#include "../TestUtilities.h"
#include "strategy/DealerStrategy.h"
#include "./HandValues.h"

class DealerStrategyTest : public ::testing::Test {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const DealerStrategy dealerStrategy;
};

class DealerStrategyTwoCardSoftHandTests : public ::testing::TestWithParam<TwoCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const DealerStrategy dealerStrategy;
};

class DealerStrategyTwoCardHardHandTests : public ::testing::TestWithParam<TwoCardHandValues> {
protected:
    Hand hand{"123", "123", "123", "123"};
    std::vector<Card> cards = TestUtilities::getTestCards();
    const DealerStrategy dealerStrategy;
};

TEST_F(DealerStrategyTest, determineMove_soft17WithThreeCards_returnsHit) {
    const Card dealerUpCard = cards.at(0); // Ace of Clubs
    hand.addCard(dealerUpCard);
    hand.addCard(dealerUpCard);
    hand.addCard(cards.at(8)); // 5 of Clubs

    const auto move = dealerStrategy.determineMove(dealerUpCard, hand);

    ASSERT_EQ(Move::EMove::HIT, move);
}

TEST_F(DealerStrategyTest, determineMove_soft17WithFourCards_returnsHit) {
    const Card dealerUpCard = cards.at(0); // Ace of Clubs
    hand.addCard(dealerUpCard);
    hand.addCard(dealerUpCard);
    hand.addCard(cards.at(4)); // 3 of Clubs
    hand.addCard(cards.at(2)); // 2 of Diamonds

    const auto move = dealerStrategy.determineMove(dealerUpCard, hand);

    ASSERT_EQ(Move::EMove::HIT, move);
}

TEST_F(DealerStrategyTest, determineMove_soft19WithFiveCards_returnsStay) {
    const Card dealerUpCard = cards.at(0); // Ace of Clubs
    hand.addCard(dealerUpCard);
    hand.addCard(dealerUpCard);
    hand.addCard(cards.at(4)); // 3 of Clubs
    hand.addCard(cards.at(2)); // 2 of Diamonds
    hand.addCard(cards.at(2)); // 2 of Diamonds

    const auto move = dealerStrategy.determineMove(dealerUpCard, hand);

    ASSERT_EQ(Move::EMove::STAY, move);
}

TEST_F(DealerStrategyTest, determineMove_hard17WithFiveCards_returnsStay) {
    const Card dealerUpCard = cards.at(0); // Ace of Clubs
    hand.addCard(dealerUpCard);
    hand.addCard(dealerUpCard);
    hand.addCard(cards.at(8)); // 5 of Clubs
    hand.addCard(cards.at(8)); // 5 of Clubs
    hand.addCard(cards.at(8)); // 5 of Clubs

    const auto move = dealerStrategy.determineMove(dealerUpCard, hand);

    ASSERT_EQ(Move::EMove::STAY, move);
}

TEST_P(DealerStrategyTwoCardSoftHandTests, determineMove_softHandTwoCards_returnsExpectedMove) {
    const auto &[card1Index, card2Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);
    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));

    const auto move = dealerStrategy.determineMove(dealerUpCard, hand);

    ASSERT_EQ(expectedMove, move);
}

TEST_P(DealerStrategyTwoCardHardHandTests, determineMove_hardHandTwoCards_returnsExpectedMove) {
    const auto &[card1Index, card2Index, dealerUpCardIndex, expectedMove] = GetParam();
    const Card dealerUpCard = cards.at(dealerUpCardIndex);
    SCOPED_TRACE(
        "Card 1: " + cards.at(card1Index).getDisplayValue() +
        ", Card 2: " + cards.at(card2Index).getDisplayValue() +
        ", Expected Move: " + ::testing::PrintToString(expectedMove)
    );

    hand.addCard(cards.at(card1Index));
    hand.addCard(cards.at(card2Index));

    const auto move = dealerStrategy.determineMove(dealerUpCard, hand);

    ASSERT_EQ(expectedMove, move);
}

INSTANTIATE_TEST_SUITE_P(
    TwoCardSoftHandTests,
    DealerStrategyTwoCardSoftHandTests,
    ::testing::Values(
        TwoCardHandValues{0, 2, 0, Move::EMove::HIT}, // Soft 13
        TwoCardHandValues{0, 4, 0, Move::EMove::HIT}, // Soft 14
        TwoCardHandValues{0, 6, 0, Move::EMove::HIT}, // Soft 15
        TwoCardHandValues{0, 8, 0, Move::EMove::HIT}, // Soft 16
        TwoCardHandValues{0, 10, 0, Move::EMove::HIT}, // Soft 17
        TwoCardHandValues{0, 12, 0, Move::EMove::STAY}, // Soft 18
        TwoCardHandValues{0, 14, 0, Move::EMove::STAY}, // Soft 19
        TwoCardHandValues{0, 16, 0, Move::EMove::STAY} // Soft 20
    )
);

INSTANTIATE_TEST_SUITE_P(
    TwoCardSoftHandTests,
    DealerStrategyTwoCardHardHandTests,
    ::testing::Values(
        TwoCardHandValues{18, 2, 0, Move::EMove::HIT}, // Hard 12
        TwoCardHandValues{18, 4, 0, Move::EMove::HIT}, // Hard 13
        TwoCardHandValues{18, 6, 0, Move::EMove::HIT}, // Hard 14
        TwoCardHandValues{18, 8, 0, Move::EMove::HIT}, // Hard 15
        TwoCardHandValues{18, 10, 0, Move::EMove::HIT}, // Hard 16
        TwoCardHandValues{18, 12, 0, Move::EMove::STAY}, // Hard 17
        TwoCardHandValues{18, 14, 0, Move::EMove::STAY}, // Hard 18
        TwoCardHandValues{18, 16, 0, Move::EMove::STAY}, // Hard 19
        TwoCardHandValues{18, 18, 0, Move::EMove::STAY}, // Hard 20
        TwoCardHandValues{18, 20, 0, Move::EMove::STAY}, // Hard 20
        TwoCardHandValues{18, 22, 0, Move::EMove::STAY}, // Hard 20
        TwoCardHandValues{18, 24, 0, Move::EMove::STAY}, // Hard 20
        TwoCardHandValues{18, 0, 0, Move::EMove::STAY} // Blackjack
    )
);
