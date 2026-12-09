#include "Character.h"

Character::Character(float health, float speed)
    : health(health), speed(speed)
{
}

void Character::takeDamage(float amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}

bool Character::isAlive() const
{
    return health > 0;
}

float Character::getHealth() const
{
    return health;
}

float Character::getSpeed() const
{
    return speed;
}