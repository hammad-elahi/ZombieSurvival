#pragma once
#include "Character.h"

class Zombie : public Character
{
private:
    sf::CircleShape shape;
    sf::Vector2f target;
    float damage;
    float attackTimer;
    bool touching;

public:
    Zombie(sf::Vector2f position);
    void setTarget(sf::Vector2f playerPos);
    void attack(Character &victim, float dt);
    void update(float dt) override;
    void draw(sf::RenderWindow &window) override;
    sf::Vector2f getPosition() const;
    void pushAwayFrom(sf::Vector2f otherPos, float minDist);
};