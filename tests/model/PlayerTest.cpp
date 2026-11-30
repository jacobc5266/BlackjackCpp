#include <gtest/gtest.h>

#include "model/Player.h"
#include "model/Turn.h"
#include "model/Shoe.h"
#include "strategy/BasicStrategy.h"

class PlayerTest : public ::testing::Test {
protected:
    BasicStrategy strategy;
    Player player{"123", 1, strategy};
    Shoe shoe;
};

TEST_F(PlayerTest, constructor_withValidArgs_constructsValidPlayerWithDefaultValues) {
    EXPECT_EQ(player.getGameId(), "123");
    EXPECT_FALSE(player.getPlayerId().empty());
    EXPECT_EQ(player.getSeatNumber(), 1);
    EXPECT_FALSE(player.isLastSeat());
    EXPECT_FALSE(player.isDealer());
}

TEST_F(PlayerTest, constructor_withValidArgs_constructsValidPlayerWithoutDefaultValues) {
    const Player player{"123", 1, strategy, true, true};

    EXPECT_EQ(player.getGameId(), "123");
    EXPECT_FALSE(player.getPlayerId().empty());
    EXPECT_EQ(player.getSeatNumber(), 1);
    EXPECT_TRUE(player.isLastSeat());
    EXPECT_TRUE(player.isDealer());
}

TEST_F(PlayerTest, createNewTurn_addsNewPlayerTurnToTurnVector) {
    player.createNewTurn("123", shoe);

    Turn turn = player.getLastTurn();

    EXPECT_EQ(turn.getGameId(), "123");
    EXPECT_EQ(turn.getPlayerId(), player.getPlayerId());
    EXPECT_EQ(turn.getRoundId(), "123");
    EXPECT_FALSE(turn.isDealerTurn());
}

TEST_F(PlayerTest, createNewTurn_multipleCalls_preservesPreviousTurns) {
    player.createNewTurn("R1", shoe);
    player.createNewTurn("R2", shoe);

    const auto turns = player.getTurns();

    ASSERT_EQ(turns.size(), 2);

    EXPECT_EQ(turns.at(0).getRoundId(), "R1");
    EXPECT_EQ(turns.at(1).getRoundId(), "R2");
}

TEST_F(PlayerTest, createNewTurn_dealerPlayer_createsDealerTurn) {
    Player dealer{"123", 0, strategy, true, true};

    dealer.createNewTurn("R1", shoe);

    const Turn turn = dealer.getLastTurn();

    EXPECT_TRUE(turn.isDealerTurn());
    EXPECT_EQ(turn.getPlayerId(), dealer.getPlayerId());
}

TEST_F(PlayerTest, getLastTurn_multipleTurns_returnsMostRecentTurn) {
    player.createNewTurn("R1", shoe);
    player.createNewTurn("R2", shoe);
    player.createNewTurn("R3", shoe);

    const Turn lastTurn = player.getLastTurn();

    EXPECT_EQ(lastTurn.getRoundId(), "R3");
}
