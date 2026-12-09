#pragma once
#include <SFML/Graphics.hpp>

class Character
{
protected:
    float health;
    float speed;

public:
    Character(float health, float speed);
    virtual ~Character() = default;

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow &window) = 0;

    void takeDamage(float amount);
    bool isAlive() const;
    float getHealth() const;
    float getSpeed() const;
};
