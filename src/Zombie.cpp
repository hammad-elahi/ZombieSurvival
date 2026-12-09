#include "Zombie.h"
#include <cmath>

Zombie::Zombie(sf::Vector2f position)
    : Character(50.f, 60.f), damage(10.f)
{
    shape.setRadius(20);
    shape.setOrigin(20, 20);
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(position);
}

void Zombie::setTarget(sf::Vector2f position)
{
    target = position;
}

void Zombie::update(float dt)
{
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2f direction = target - pos;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 55)
    {
        direction /= length;
        shape.move(direction * speed * dt);
    }
}

void Zombie::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}