#include "Character.h"

Character::Character(float health, float speed)
{
    this->health = health;
    this->speed = speed;
}

void Character::takeDamage(float amount)
{
    if (health > 0)
    {
        health -= amount;
    }
    if (health <= 0)
    {
        health = 0;
    }
}

bool Character::isAlive() const
{
    return health > 0;
}