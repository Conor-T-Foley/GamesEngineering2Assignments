#include <gtest/gtest.h>
#include "Level.h"

TEST(Level, BallAtHoleCenterDetectedAsInHole)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    ASSERT_FLOAT_EQ(100.0f, level.getHolePosition().x);
    ASSERT_FLOAT_EQ(100.0f, level.getHolePosition().y);

    // Argument to isBallInHole is the ball position
    EXPECT_TRUE(level.isBallInHole(sf::Vector2f(100.0f, 100.0f)));
}