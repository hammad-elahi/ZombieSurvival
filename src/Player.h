#pragma once
#include <SFML/Graphics.hpp>

class Player
{
private:
    sf::CircleShape shape;
    float speed;

public:
    Player();
    void update(float dt);
    void draw(sf::RenderWindow &window);
};