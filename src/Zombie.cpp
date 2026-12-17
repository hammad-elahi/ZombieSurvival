#include "Zombie.h"
#include <cmath>

Zombie::Zombie(sf::Vector2f position)
    : Character(150.f, 60.f), damage(10.f), attackTimer(0.f), touching(false)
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

void Zombie::attack(Character &victim, float dt)
{
    if (!touching)
    {
        attackTimer = 0.f;
        return;
    }

    attackTimer += dt;
    if (attackTimer >= 0.7f)
    {
        victim.takeDamage(damage);
        attackTimer = 0.f;
    }
}

void Zombie::update(float dt)
{
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2f direction = target - pos;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    touching = (length <= 55);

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

sf::Vector2f Zombie::getPosition() const
{
    return shape.getPosition();
}

void Zombie::pushAwayFrom(sf::Vector2f otherPos, float minDist)
{
    // arrow from the other zombie to me, and how long it is
    sf::Vector2f diff = shape.getPosition() - otherPos;
    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

    // overlapping, so I move back half the overlap (dist > 0 avoids dividing by zero)
    if (dist < minDist && dist > 0.f)
        shape.move(diff / dist * ((minDist - dist) / 2.f));
}