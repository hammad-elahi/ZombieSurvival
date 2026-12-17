#include "Player.h"
#include <cmath>

Player::Player() : Character(100.f, 200.f)
{
    shape.setRadius(35);
    shape.setOrigin(35, 35);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(640, 360);
}

bool Player::wantsToShoot() const
{
    return sf::Mouse::isButtonPressed(sf::Mouse::Left);
}

void Player::update(float dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        shape.move(speed * dt, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        shape.move(-speed * dt, 0);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        shape.move(0, -speed * dt);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        shape.move(0, speed * dt);

    sf::Vector2f p = shape.getPosition();

    if (p.x < 35)
        p.x = 35;

    if (p.x > 1280 - 35)
        p.x = 1280 - 35;

    if (p.y < 35)
        p.y = 35;

    if (p.y > 720 - 35)
        p.y = 720 - 35;

    shape.setPosition(p);
}

void Player::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}

sf::Vector2f Player::getPosition() const
{
    return shape.getPosition();
}

void Player::setPosition(sf::Vector2f pos)
{
    shape.setPosition(pos);
}

void Player::pushOutOf(sf::Vector2f otherPos, float otherRadius)
{
    // arrow from the other circle to me, and how long it is
    sf::Vector2f diff = shape.getPosition() - otherPos;
    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

    // touching distance: my radius + their radius
    float minDist = shape.getRadius() + otherRadius;

    // overlapping, so slide back until we just touch (dist > 0 avoids dividing by zero)
    if (dist < minDist && dist > 0.f)
        shape.move(diff / dist * (minDist - dist));
}