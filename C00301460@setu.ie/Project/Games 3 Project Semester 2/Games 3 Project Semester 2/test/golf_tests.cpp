#include <gtest/gtest.h>
#include "Ball.h"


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