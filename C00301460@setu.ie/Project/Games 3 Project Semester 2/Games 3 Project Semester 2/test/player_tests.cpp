#include <gtest/gtest.h>
#include "Player.h"

TEST(Player, MaxCLubDistanceIsCorrectWhenNotInABunker)
{
    Player player;
    // Driver is the default club until switched out so I'll use driver distances
    EXPECT_FLOAT_EQ(650.0f, player.getMaxClubDistance());
}