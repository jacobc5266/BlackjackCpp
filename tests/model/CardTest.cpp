#include <gtest/gtest.h>
#include "model/Card.h"

struct CardRankTests {
    Card::Rank rank;
    int value;
    std::optional<int> altValue;
};

struct CardSuitTests {
    Card::Rank rank;
    Card::Suit suit;
    int value;
    std::optional<int> altValue;
};

class CardRankTest :
    public ::testing::TestWithParam<CardRankTests> {};

class CardSuitTest
    : public ::testing::TestWithParam<CardSuitTests> {};

TEST_P(CardRankTest, constructor_withRankParms_constructsValidCard) {
    const auto&[rank, value, altValue] = GetParam();

    const Card card(rank, Card::Suit::CLUBS);

    EXPECT_EQ(card.getRank(), rank);
    EXPECT_EQ(card.getSuit(), Card::Suit::CLUBS);
    EXPECT_EQ(card.getValue(), value);
    EXPECT_EQ(card.getAltValue(), altValue);
}

TEST_P(CardSuitTest, constructor_withSuitParms_constructsValidCard) {
    const auto&[rank, suit, value, altValue] = GetParam();

    const Card card(rank, suit);

    EXPECT_EQ(card.getRank(), rank);
    EXPECT_EQ(card.getSuit(), suit);
    EXPECT_EQ(card.getValue(), value);
    EXPECT_EQ(card.getAltValue(), altValue);
}

INSTANTIATE_TEST_SUITE_P(
    CardRanks,
    CardRankTest,
    ::testing::Values(
        CardRankTests{Card::Rank::TWO, 2, std::nullopt},
        CardRankTests{Card::Rank::THREE, 3, std::nullopt},
        CardRankTests{Card::Rank::FOUR, 4, std::nullopt},
        CardRankTests{Card::Rank::FIVE, 5, std::nullopt},
        CardRankTests{Card::Rank::SIX, 6, std::nullopt},
        CardRankTests{Card::Rank::SEVEN, 7, std::nullopt},
        CardRankTests{Card::Rank::EIGHT, 8, std::nullopt},
        CardRankTests{Card::Rank::NINE, 9, std::nullopt},
        CardRankTests{Card::Rank::TEN, 10, std::nullopt},
        CardRankTests{Card::Rank::JACK, 10, std::nullopt},
        CardRankTests{Card::Rank::QUEEN, 10, std::nullopt},
        CardRankTests{Card::Rank::KING, 10, std::nullopt},
        CardRankTests{Card::Rank::ACE, 11, std::optional<int> {1}}
    )
);

INSTANTIATE_TEST_SUITE_P(
    CardSuits,
    CardSuitTest,
    ::testing::Values(
        CardSuitTests{Card::Rank::TWO, Card::Suit::CLUBS, 2, std::nullopt},
        CardSuitTests{Card::Rank::THREE, Card::Suit::DIAMONDS, 3, std::nullopt},
        CardSuitTests{Card::Rank::FOUR, Card::Suit::HEARTS, 4, std::nullopt},
        CardSuitTests{Card::Rank::FIVE, Card::Suit::SPADES, 5, std::nullopt}
    )
);
