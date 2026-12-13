#include "Bullet.h"

Bullet::Bullet(sf::Vector2f startPosition, sf::Vector2f dir)
    : direction(dir), speed(1500.f)
{
    shape.setRadius(5.f);
    shape.setFillColor(sf::Color::Yellow);
    shape.setOrigin(5.f, 5.f);
    shape.setPosition(startPosition);
}

void Bullet::update(float dt)
{
    shape.move(direction * speed * dt);
}

void Bullet::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}

sf::Vector2f Bullet::getPosition() const
{
    return shape.getPosition();
}