#include "Ball.h"
#include <iostream>
#include <algorithm>

Ball::Ball()
{
    ballShape.setFillColor(sf::Color::White);
    ballShape.setRadius(2.5);
    ballShape.setPosition(sf::Vector2f(995, 980));
}

void Ball::render(sf::RenderWindow& t_gameWindow)
{
    if (!isBallVisible) return;

    t_gameWindow.draw(ballShape);
}

void Ball::setTarget(sf::Vector2f t_target)
{
    target = t_target;
    ballStartPosition = ballShape.getPosition();
}

void Ball::startShot(sf::Vector2f t_target, float t_shotPower, BallPhysics t_ballPhysics)
{
    ballStartPosition = ballShape.getPosition();
    target = t_target;

    sf::Vector2f shotVector = target - ballStartPosition;
    targetAfterPower = ballStartPosition + shotVector * t_shotPower;

    maxBounces = t_ballPhysics.maxBounces;
    bounceDamping = t_ballPhysics.bounceDampening;
    rollFriction = t_ballPhysics.rollFriction;
    maxBounceHeight = t_ballPhysics.maxBounceHeight;

    bounceCount = 0;
    isInFlight = true;
    isMoving = true;
    height = 0.0f;
    heightVelocity = maxBounceHeight * t_shotPower;
}

void Ball::updateBall(sf::Time t_deltaTime)
{
    if (!isMoving) return;

    float dt = t_deltaTime.asSeconds();
    sf::Vector2f currentPos = ballShape.getPosition();

    if (isInFlight)
    {
        sf::Vector2f toTarget = targetAfterPower - currentPos;
        float distance = length(toTarget);

        if (distance <= 5.0f)
        {
            ballShape.setPosition(targetAfterPower);
            isInFlight = false;

            sf::Vector2f shotDirection = targetAfterPower - ballStartPosition;
            float shotLength = length(shotDirection);
            if (shotLength == 0.0f)
            {
                ballVelocity = {0.0f,0.0f};
            }
            else
            {
                ballVelocity = (shotDirection / shotLength) * ballSpeed * 0.4f;
            }
        }
        else
        {
            sf::Vector2f direction = toTarget / distance;
            float moveAmount = ballSpeed * dt;
            ballShape.setPosition(currentPos + direction * moveAmount);

            sf::Vector2f toStart = targetAfterPower - ballStartPosition;
            float totalDistance = length(toStart);
            float distanceTravelled = length(ballShape.getPosition() - ballStartPosition);
            float progress = std::clamp(distanceTravelled / totalDistance, 0.0f, 1.0f);
            float arcProgress = 1.0f - std::abs(progress * 2.0f - 1.0f);
            height = arcProgress * 100.0f;
        }
    }
    else
    {
        heightVelocity -= heightGravity * dt;
        height += heightVelocity * dt;

        if (height <= 0.0f && heightVelocity < 0.0f)
        {
            height = 0.0f;
            bounceCount++;

            if (bounceCount >= maxBounces)
            {
                heightVelocity = 0.0f;
            }
            else
            {
                heightVelocity = std::abs(heightVelocity) * bounceDamping;
            }
        }

        ballVelocity *= rollFriction;
        currentPos = ballShape.getPosition();
        currentPos += ballVelocity * dt;
        ballShape.setPosition(currentPos);

        if (length(ballVelocity) < 2.0f && height <= 0.0f)
        {
            ballVelocity = { 0.0f, 0.0f };
            isMoving = false;
            return;
        }
    }

    float radius = 2.5f + (height / 100.0f) * (maxScale - 2.5f);
    radius = std::clamp(radius, 2.5f, maxScale);
    ballShape.setRadius(radius);
}

float Ball::length(sf::Vector2f t_toTarget)
{
    return std::sqrt(t_toTarget.x * t_toTarget.x + t_toTarget.y * t_toTarget.y);
}

void Ball::resetBall()
{
    isMoving = false;
    isInFlight = true;
    bounceCount = 0;
    ballVelocity = { 0.0f, 0.0f };
    ballShape.setRadius(2.5f);
    ballShape.setPosition(resetPosition);
    height = 0.0f;
    heightVelocity = 0.0f;
}

sf::Vector2f Ball::getPosition()
{
    return ballShape.getPosition();
}

bool Ball::isBallMoving()
{
    return isMoving;
}

void Ball::placeBallOnGreenForDebug()
{
    ballShape.setPosition(sf::Vector2f(1000.0f, 100.0f));
}

void Ball::stopBallAtPosition(sf::Vector2f t_position)
{
    ballShape.setPosition(t_position);
    isMoving = false;
}

void Ball::setMaxScaleFromClub(float t_maxScale)
{
    maxScale = t_maxScale;
}

bool Ball::isBallInFlight()
{
    return isInFlight;
}

float Ball::getBallHeight()
{
    return height;
}

void Ball::setVisible(bool t_visible)
{
    isBallVisible = t_visible;
}

bool Ball::isVisible()
{
    return isBallVisible;
}

void Ball::setResetPosition(sf::Vector2f t_resetPosition)
{
    resetPosition = t_resetPosition;
}


