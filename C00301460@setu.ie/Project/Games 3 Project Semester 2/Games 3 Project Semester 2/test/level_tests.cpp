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

TEST(Level, BallOnLipOfHoleDetectedAsInHole)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    // Detection radius is 5px so moving the ball 5px off center should still count as in
    EXPECT_TRUE(level.isBallInHole(sf::Vector2f(105.0f, 100.0f)));
}

TEST(Level, BallMoreThan5pxFromCenterDoesntCountAsIn)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_FALSE(level.isBallInHole(sf::Vector2f(105.01f, 100.0f)));
}

TEST(Level, Ball5pxDiagonallyFromHoleCenterCountsAsIn)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_TRUE(level.isBallInHole(sf::Vector2f(103.0f, 104.0f)));
}

TEST(Level, BallInFirstHazardCountsAsInWater)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/water_test.yaml");

    EXPECT_TRUE(level.isBallInWater(sf::Vector2f(300.0f,300.0f)));
}

TEST(Level, BallInSecondHazardCountsAsInWater)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/water_test.yaml");

    EXPECT_TRUE(level.isBallInWater(sf::Vector2f(600.0f,300.0f)));
}

TEST(Level, BallBetweenWaterHazardsDoesntCountAsInWater)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/water_test.yaml");

    EXPECT_FALSE(level.isBallInWater(sf::Vector2f(450.0f,300.0f)));
}

TEST(Level, BallAtBunkerCenterIsInBunker)
{
    Level level;
    // Bunker is at (1000, 400), its radius is 50 and its scale is (3, 1) so 150px wide and 50px tall
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_TRUE(level.isBallInBunker(sf::Vector2f(1000.0f, 400.0f)));
}

TEST(Level, BallAtBunkersWidthEdgeIsInBunker)
{
    Level level;
    // Bunker is at (1000, 400), its radius is 50 and its scale is (3, 1) so 150px wide and 50px tall
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_TRUE(level.isBallInBunker(sf::Vector2f(1150.0f, 400.0f)));
}

TEST(Level, BallAtBunkersHeightEdgeIsInBunker)
{
    Level level;
    // Bunker is at (1000, 400), its radius is 50 and its scale is (3, 1) so 150px wide and 50px tall
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_TRUE(level.isBallInBunker(sf::Vector2f(1000.0f, 450.0f)));
}

TEST(Level, BallJustOutsideHeightIsNotInBunker)
{
    Level level;
    // Bunker is at (1000, 400), its radius is 50 and its scale is (3, 1) so 150px wide and 50px tall
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_FALSE(level.isBallInBunker(sf::Vector2f(1000.0f, 451.0f)));
}

TEST(Level, BallInsideBoundingBoxCornerIsNotInBunker)
{
    // Ball within the bounding box should not trigger as being in the bunker as it uses an ellipse test for collision

    Level level;
    // Bunker is at (1000, 400), its radius is 50 and its scale is (3, 1) so 150px wide and 50px tall
    level.loadLevelDataFromFile("test/levelElements/hole_test.yaml");

    EXPECT_FALSE(level.isBallInBunker(sf::Vector2f(1100.0f, 445.0f)));
}