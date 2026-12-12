#include <gtest/gtest.h>
#include "Player.h"

TEST(Player, MaxCLubDistanceIsCorrectWhenNotInABunker)
{
    Player player;
    // Driver is the default club until switched out so I'll use driver distances
    EXPECT_FLOAT_EQ(650.0f, player.getMaxClubDistance());
}

TEST(Player, MaxClubDistanceCorrectlyReducedWhenHittingFromBunker)
{
    Player player;
    player.setInBunker(true);
    // A penalty of 0.8 x distance should apply when the ball is being hit from a bunker
    // 650.0 x 0.8 = 520
    EXPECT_FLOAT_EQ(520.0f, player.getMaxClubDistance());
}

TEST(Player, WaterPenaltyAddsShotAndReplacesBall)
{
    Player player;
    // Starting Position for the shot
    player.placeBallAtPosition({500.0f,500.0f});
    // The power bar values are filled in from a different part of the code so this ensures no garbage values
    player.resetPowerBar();

    player.executeShot();
    ASSERT_EQ(1, player.getShotsOnCurrentHole());

    // This simlates the ball going in the water, its not needed to actually put it in the water as only addPenaltyShot() is being tested
    player.getBall()->stopBallAtPosition({800.0f,800.0f});
    player.getBall()->setVisible(false);

    player.addPenaltyShot();

    EXPECT_EQ(2, player.getShotsOnCurrentHole());
    EXPECT_FLOAT_EQ(500.0f, player.getBallPositon().x);
    EXPECT_FLOAT_EQ(500.0f, player.getBallPositon().y);
    EXPECT_FALSE(player.isTheBallMoving());
    EXPECT_TRUE(player.getBall()->isVisible());
}