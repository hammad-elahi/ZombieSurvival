#pragma once
#include <SFML/Graphics.hpp>
#include "Character.h"

class Player : public Character
{
private:
    sf::CircleShape shape;

public:
    Player();
    bool wantsToShoot() const;
    void update(float dt) override;
    void draw(sf::RenderWindow &window) override;
    sf::Vector2f getPosition() const;
    void setPosition(sf::Vector2f pos);
    void pushOutOf(sf::Vector2f otherPos, float otherRadius);
};