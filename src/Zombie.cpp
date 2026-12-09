#include "Zombie.h"

Zombie::Zombie(sf::Vector2f position)
    : Character(50.f, 60.f), damage(10.f)
{
    shape.setRadius(20);
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(position);
}

void Zombie::setTarget(sf::Vector2f position)
{
    target = position;
}

void Zombie::update(float dt) {}
void Zombie::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}