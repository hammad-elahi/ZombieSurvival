#include "Player.h"

Player::Player() : Character(100.f, 200.F)
{
    shape.setRadius(35);
    shape.setOrigin(35, 35);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(375, 275);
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
}

void Player::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}

sf::Vector2f Player::getPosition() const
{
    return shape.getPosition();
}