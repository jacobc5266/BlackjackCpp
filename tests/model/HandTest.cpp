#include <gtest/gtest.h>
#include "model/Hand.h"
#include <vector>
#include "exceptions/InvalidSplitException.h"
#include "../TestUtilities.h"

class HandTest : public ::testing::Test {
protected:
    Hand hand {"123", "123", "123", "123"};
    std::vector<Card> cardVector = TestUtilities::getTestCards();
};

TEST_F(HandTest, addCard_increasesHandSize) {
    const auto initialHandSize = hand.getCards().size();

    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(10)); // Six
    const int handValue = cardVector.at(0).getValue() + cardVector.at(10).getValue();

    EXPECT_EQ(initialHandSize, 0);
    EXPECT_NE(hand.getCards().size(), initialHandSize);
    EXPECT_EQ(hand.getCards().size(), 2);
    EXPECT_EQ(hand.getFinalHandValue(), handValue);
}

TEST_F(HandTest, splitHand_withValidPair_returnsNewHand) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(1)); // Ace

    const Hand newHand = hand.splitHand();

    EXPECT_EQ(hand.getCards().size(), 1);
    EXPECT_EQ(newHand.getCards().size(), 1);
    EXPECT_EQ(hand.getFinalHandValue(), 11);
    EXPECT_EQ(newHand.getFinalHandValue(), 11);
    EXPECT_EQ(hand.getCards().front().getRank(), Card::Rank::ACE);
    EXPECT_EQ(newHand.getCards().front().getRank(), Card::Rank::ACE);
    EXPECT_TRUE(hand.isFromSplit());
    EXPECT_NE(hand.getHandId(), newHand.getHandId());
}

TEST_F(HandTest, splitHand_withEmptyHand_throwsInvalidSplitException) {
    EXPECT_THROW(hand.splitHand(), InvalidSplitException);
}

TEST_F(HandTest, splitHand_withOneCardInHand_throwsInvalidSplitException) {
    hand.addCard(cardVector.at(0)); // Ace

    EXPECT_THROW(hand.splitHand(), InvalidSplitException);
}

TEST_F(HandTest, splitHand_withThreeCardsInHand_throwsInvalidSplitException) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(1)); // Ace
    hand.addCard(cardVector.at(1)); // Ace

    EXPECT_THROW(hand.splitHand(), InvalidSplitException);
}

TEST_F(HandTest, splitHand_withTwoDifferentCardsInHand_throwsInvalidSplitException) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(5)); // Three

    EXPECT_THROW(hand.splitHand(), InvalidSplitException);
}

TEST_F(HandTest, splitHand_withSameValueDifferentRanks_throwsInvalidSplitException) {
    hand.addCard(cardVector.at(20)); // Jack
    hand.addCard(cardVector.at(22)); // Queen

    EXPECT_THROW(hand.splitHand(), InvalidSplitException);
}

TEST_F(HandTest, calculateHandValue_noAce_calculatesCorrectValues) {
    hand.addCard(cardVector.at(25)); // King
    hand.addCard(cardVector.at(25)); // King

    EXPECT_EQ(hand.getHandValue(), 20);
    EXPECT_EQ(hand.getAltHandValue(), 20);
}


TEST_F(HandTest, calculateHandValue_withAce_calculatesCorrectValues) {
    const Card card1 = cardVector.at(0); // Ace
    const Card card2 = cardVector.at(1); // Ace
    const Card card3 = cardVector.at(16); // Nine

    hand.addCard(card1);
    hand.addCard(card2);
    hand.addCard(card3);

    EXPECT_EQ(hand.getHandValue(), 31);
    EXPECT_EQ(hand.getAltHandValue(), 21);
    EXPECT_EQ(hand.getFinalHandValue(), 21);
}

TEST_F(HandTest, calculateHandValue_withAceNoDowngrade_calculatesCorrectValues) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(8)); // Five

    EXPECT_EQ(hand.getHandValue(), 16);
    EXPECT_EQ(hand.getAltHandValue(), 16);
    EXPECT_EQ(hand.getFinalHandValue(), 16);
}

TEST_F(HandTest, calculateHandValue_withAceWithDowngrade_calculatesCorrectValues) {
    hand.addCard(cardVector.at(0));  // Ace
    hand.addCard(cardVector.at(8));  // Five
    hand.addCard(cardVector.at(16)); // Nine

    EXPECT_EQ(hand.getHandValue(), 25);
    EXPECT_EQ(hand.getAltHandValue(), 15);
    EXPECT_EQ(hand.getFinalHandValue(), 15);
}

TEST_F(HandTest, calculateHandValue_withTwoAcesWithDowngradeAsNeeded_calculatesCorrectValues) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(1)); // Ace
    hand.addCard(cardVector.at(10)); // Six

    EXPECT_EQ(hand.getHandValue(), 28);
    EXPECT_EQ(hand.getAltHandValue(), 18);
    EXPECT_EQ(hand.getFinalHandValue(), 18);
}

TEST_F(HandTest, calculateHandValue_withThreeAcesDowngradesAsNeeded_calculatesCorrectValues) {
    hand.addCard(cardVector.at(0));  // Ace
    hand.addCard(cardVector.at(1));  // Ace
    hand.addCard(cardVector.at(0));  // Ace
    hand.addCard(cardVector.at(14)); // Eight

    EXPECT_EQ(hand.getHandValue(), 41);
    EXPECT_EQ(hand.getAltHandValue(), 21);
    EXPECT_EQ(hand.getFinalHandValue(), 21);
}

TEST_F(HandTest, calculateHandValue_withFourAcesDowngradesAsNeeded_calculatesCorrectValues) {
    hand.addCard(cardVector.at(14)); // Eight
    hand.addCard(cardVector.at(4));  // Three
    hand.addCard(cardVector.at(0));  // Ace
    hand.addCard(cardVector.at(1));  // Ace
    hand.addCard(cardVector.at(0));  // Ace
    hand.addCard(cardVector.at(10)); // Six
    hand.addCard(cardVector.at(1));  // Ace

    EXPECT_EQ(hand.getHandValue(), 61);
    EXPECT_EQ(hand.getAltHandValue(), 21);
    EXPECT_EQ(hand.getFinalHandValue(), 21);
}

TEST_F(HandTest, calculateHandValue_bustsAfterAceDowngrade_calculatesCorrectValues) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(25)); // King
    hand.addCard(cardVector.at(0));  // Ace
    hand.addCard(cardVector.at(4));  // Three

    EXPECT_EQ(hand.getHandValue(), 34);
    EXPECT_EQ(hand.getAltHandValue(), 24);
    EXPECT_EQ(hand.getFinalHandValue(), 24);
}

TEST_F(HandTest, isBlackjack_withBlackjack_returnsTrue) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(25)); // King

    EXPECT_TRUE(hand.isBlackjack());
}

TEST_F(HandTest, isBlackjack_noBlackjack_returnsFalse) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(4)); // Three

    EXPECT_FALSE(hand.isBlackjack());
}

TEST_F(HandTest, isBlackjack_threeCardsInHand_returnsFalse) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(4)); // Three
    hand.addCard(cardVector.at(25)); // King

    EXPECT_FALSE(hand.isBlackjack());
}

TEST_F(HandTest, isBlackjack_fromSplitHandWithAces_returnsFalse) {
    hand.addCard(cardVector.at(0)); // Ace
    hand.addCard(cardVector.at(1)); // Ace
    Hand newHand = hand.splitHand();
    hand.addCard(cardVector.at(25)); // Add King
    newHand.addCard(cardVector.at(25)); // Add King

    EXPECT_FALSE(hand.isBlackjack());
    EXPECT_FALSE(newHand.isBlackjack());
    EXPECT_EQ(hand.getFinalHandValue(), 21);
    EXPECT_EQ(newHand.getFinalHandValue(), 21);

}

TEST_F(HandTest, isBlackjack_fromSplitHandWithKings_returnsFalse) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(25)); // King
    Hand newHand = hand.splitHand();
    hand.addCard(cardVector.at(0)); // Add Ace
    newHand.addCard(cardVector.at(0)); // Add Ace

    EXPECT_FALSE(hand.isBlackjack());
    EXPECT_FALSE(newHand.isBlackjack());
    EXPECT_EQ(hand.getFinalHandValue(), 21);
    EXPECT_EQ(newHand.getFinalHandValue(), 21);

}

TEST_F(HandTest, isPush_bothPlayersBlackjack_returnsTrue) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(0)); // Ace

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(0)); // Ace

    EXPECT_TRUE(Hand::isPush(dealerHand, hand));
}

TEST_F(HandTest, isPush_bothPlayersBust_returnsFalse) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(8)); // Five
    hand.addCard(cardVector.at(24)); // King

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(8)); // Five
    dealerHand.addCard(cardVector.at(24)); // King

    EXPECT_FALSE(Hand::isPush(dealerHand, hand));
}

TEST_F(HandTest, isPush_withMatchingHandNoBust_returnsTrue) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(24)); // King

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(24)); // King

    EXPECT_TRUE(Hand::isPush(dealerHand, hand));
}

TEST_F(HandTest, isPlayerWin_dealerBustPlayerNoBust_returnsTrue) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(24)); // King

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(8)); // Five
    dealerHand.addCard(cardVector.at(24)); // King

    EXPECT_TRUE(Hand::isPlayerWin(dealerHand, hand));
}

TEST_F(HandTest, isPlayerWin_NoBustPlayerBlackjack_returnsTrue) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(0)); // Ace

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(24)); // King

    EXPECT_TRUE(Hand::isPlayerWin(dealerHand, hand));
}

TEST_F(HandTest, isPlayerWin_NoBustPlayerBiggerHand_returnsTrue) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(24)); // King

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(12)); // Seven

    EXPECT_TRUE(Hand::isPlayerWin(dealerHand, hand));
}

TEST_F(HandTest, isPlayerWin_dealerAndPlayerBust_returnsFalse) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(8)); // Five
    hand.addCard(cardVector.at(24)); // King

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(8)); // Five
    dealerHand.addCard(cardVector.at(24)); // King

    EXPECT_FALSE(Hand::isPlayerWin(dealerHand, hand));
}

TEST_F(HandTest, isPlayerWin_NoBustDealerBiggerHand_returnsFalse) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(12)); // Seven

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(24)); // King

    EXPECT_FALSE(Hand::isPlayerWin(dealerHand, hand));
}

TEST_F(HandTest, isPlayerWin_NoBustDealerBlackjack_returnsFALSE) {
    hand.addCard(cardVector.at(24)); // King
    hand.addCard(cardVector.at(24)); // King

    Hand dealerHand {"123", "123", "123", "123"};
    dealerHand.addCard(cardVector.at(24)); // King
    dealerHand.addCard(cardVector.at(0)); // Ace

    EXPECT_FALSE(Hand::isPlayerWin(dealerHand, hand));
}
