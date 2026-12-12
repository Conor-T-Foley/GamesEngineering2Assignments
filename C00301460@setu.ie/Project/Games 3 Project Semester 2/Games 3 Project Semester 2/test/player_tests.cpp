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