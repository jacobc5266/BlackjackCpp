//
// Created by Jacob Candelaria on 11/5/26.
//

#include <gtest/gtest.h>
#include "model/Shoe.h"
#include "model/Card.h"
#include <algorithm>

class ShoeTest : public ::testing::Test {
    protected:
    int NUM_DECKS {6};
    Shoe shoe {NUM_DECKS};
};

struct ShoePenetrationTests {
    int numDecks;
    int expectedMinCutPosition;
    int expectedMaxCutPosition;
};

class ShoePenetrationTest : public ::testing::TestWithParam<ShoePenetrationTests> {};

TEST_F(ShoeTest, constructor_createsShoeWithCorrectNumberOfCards) {
    ASSERT_EQ(static_cast<int>(shoe.getShoe().size()), (NUM_DECKS * 52));
}

TEST_F(ShoeTest, constructor_createsShoeWithCorrectNumberOfCardsPerRankAndSuit) {
    for (const auto rank : Card::allRanks()) {
        for (const auto suit : Card::allSuits()) {
            const Card expected{rank, suit};

            EXPECT_EQ(
                std::ranges::count(shoe.getShoe(), expected),
                NUM_DECKS
            );
        }
    }
}

TEST_F(ShoeTest, drawCard_reducesShoeSizeByOne) {
    const auto initialShoeSize = shoe.getShoe().size();

    shoe.drawCard();

    EXPECT_EQ(shoe.getShoe().size(), initialShoeSize - 1);
}

TEST_P(ShoePenetrationTest, constructor_setsPenetrationValueWithinExpectedRange) {
    const auto [numDecks, expectedMinCutPosition, expectedMaxCutPosition] = GetParam();
    const Shoe shoe {numDecks};

    const int penetrationValue = shoe.getShoePenetrationValue();

    EXPECT_GE(penetrationValue, expectedMinCutPosition);
    EXPECT_LE(penetrationValue, expectedMaxCutPosition);

}

TEST_F(ShoeTest, isCutCardReached_returnsTrueAtShoePenetrationValue) {
    const int shoePenetrationValue = shoe.getShoePenetrationValue();
    while (!shoe.isCutCardReached()) {
        shoe.drawCard();
    }

    EXPECT_EQ(shoePenetrationValue, static_cast<int>(shoe.getShoe().size()));

}

INSTANTIATE_TEST_SUITE_P(
    ShoePenetration,
    ShoePenetrationTest,
    ::testing::Values(
        ShoePenetrationTests{1, 13, 26},
        ShoePenetrationTests{2, 30, 31},
        ShoePenetrationTests{4, 30, 62},
        ShoePenetrationTests{6, 30, 94},
        ShoePenetrationTests{8, 30, 125}
    )
);

