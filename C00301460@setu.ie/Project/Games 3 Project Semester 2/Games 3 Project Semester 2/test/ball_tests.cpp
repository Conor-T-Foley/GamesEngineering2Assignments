#include <gtest/gtest.h>
#include "Ball.h"
#include "Level.h"

TEST(Ball, StartShotMakesBallMove)
{
    Ball ball;
    // maxBounces, bounceDampening, rollFriction, maxBounceHeight
    BallPhysics driverPhysics{2, 0.25f, 0.99f, 150.0f};
    EXPECT_FALSE(ball.isBallMoving());

    // Target, shotpower, physics
    ball.startShot(sf::Vector2f(995.0f, 600.0f), 1.0f, driverPhysics);

    EXPECT_TRUE(ball.isBallMoving());
}

TEST(Ball, StopBallAtPositionStopsAndPlacesTheBall)
{
    Ball ball;
    // maxBounces, bounceDampening, rollFriction, maxBounceHeight
    BallPhysics driverPhysics{2, 0.25f, 0.99f, 150.0f};

    ball.startShot(sf::Vector2f(995.0f, 600.0f), 1.0f, driverPhysics);

    ASSERT_TRUE(ball.isBallMoving());

    ball.stopBallAtPosition(sf::Vector2f{990.0f, 500.0f});

    EXPECT_FALSE(ball.isBallMoving());
    EXPECT_FLOAT_EQ(990.0f, ball.getPosition().x);
    EXPECT_FLOAT_EQ(500.0f, ball.getPosition().y);
}

TEST(Ball, FullPowerShotLandsWhereExpected)
{
    Ball ball;

    // maxBounces, bounceDampening, rollFriction, maxBounceHeight
    BallPhysics driverPhysics{2, 0.25f, 0.99f, 150.0f};

    // Target, shotpower, physics
    ball.startShot(sf::Vector2f(990.0f, 600.0f), 1.0f, driverPhysics);

    while (ball.isBallInFlight())
    {
        ball.updateBall(sf::seconds(1.0f / 60.0f));
    }

    EXPECT_FLOAT_EQ(990.0f, ball.getPosition().x);
    EXPECT_FLOAT_EQ(600.0f, ball.getPosition().y);
}

TEST(Ball, MediumPowerShotLandsWhereExpected)
{
    Ball ball;

    // maxBounces, bounceDampening, rollFriction, maxBounceHeight
    BallPhysics driverPhysics{2, 0.25f, 0.99f, 150.0f};

    // Target, shotpower, physics
    ball.startShot(sf::Vector2f(990.0f, 600.0f), 0.6f, driverPhysics); 
    // For shot power, anyting <=0.5 is low power, > 0.5 <= 0.8 is meduim and >0.8 is full power
    // Formula for landing spot is targetAfterPower = start + (target - start) * power
    // Ball start pos is (995, 980), the target is (990, 600), the power is 0.6
    // The landing spot for this test should be (992,752)

    while (ball.isBallInFlight())
    {
        ball.updateBall(sf::seconds(1.0f / 60.0f));
    }

    EXPECT_FLOAT_EQ(992.0f, ball.getPosition().x);
    EXPECT_FLOAT_EQ(752.0f, ball.getPosition().y);

}

TEST(Ball, LowPowerShotLandsWhereExpected)
{
    Ball ball;

    // maxBounces, bounceDampening, rollFriction, maxBounceHeight
    BallPhysics driverPhysics{2, 0.25f, 0.99f, 150.0f};

    // Target, shotpower, physics
    ball.startShot(sf::Vector2f(990.0f, 600.0f), 0.3f, driverPhysics); 
    // For shot power, anyting <=0.5 is low power, > 0.5 <= 0.8 is meduim and >0.8 is full power
    // Formula for landing spot is targetAfterPower = start + (target - start) * power
    // Ball start pos is (995, 980), the target is (990, 600), the power is 0.3
    // The landing spot for this test should be (993.5, 866)

    while (ball.isBallInFlight())
    {
        ball.updateBall(sf::seconds(1.0f / 60.0f));
    }

    EXPECT_FLOAT_EQ(993.5f, ball.getPosition().x);
    EXPECT_FLOAT_EQ(866.0f, ball.getPosition().y);

}

TEST(Ball, ZeroPowerShotStaysInStartingPosition)
{
    Ball ball;

    // maxBounces, bounceDampening, rollFriction, maxBounceHeight
    BallPhysics driverPhysics{2, 0.25f, 0.99f, 150.0f};

    // Target, shotpower, physics
    ball.startShot(sf::Vector2f(990.0f, 600.0f), 0.0f, driverPhysics); 
    // For shot power, anyting <=0.5 is low power, > 0.5 <= 0.8 is meduim and >0.8 is full power
    // Formula for landing spot is targetAfterPower = start + (target - start) * power
    // Ball start pos is (995, 980), the target is (990, 600), the power is 0.0
    // The ball shouldnt move and stay at (995, 980)

    while (ball.isBallMoving())
    {
        ball.updateBall(sf::seconds(1.0f / 60.0f));
    }

    EXPECT_FLOAT_EQ(995.0f, ball.getPosition().x);
    EXPECT_FLOAT_EQ(980.0f, ball.getPosition().y);
}

TEST(Ball, ResetBallReturnsTheBallToTheTeebox)
{
    Level level;
    level.loadLevelDataFromFile("test/levelElements/reset_test.yaml");

    // Teebox at (200,300) + half its size 60x40 for center
    sf::Vector2f teeBoxPos = level.getTeeBoxPosition();
    ASSERT_FLOAT_EQ(230.0f, teeBoxPos.x);
    ASSERT_FLOAT_EQ(320.0f, teeBoxPos.y);

    Ball ball;
    ball.stopBallAtPosition({700.0f,700.0f});

    ball.setResetPosition(teeBoxPos);

    ball.resetBall();

    EXPECT_FLOAT_EQ(teeBoxPos.x, ball.getPosition().x);
    EXPECT_FLOAT_EQ(teeBoxPos.y, ball.getPosition().y);
}

