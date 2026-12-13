#pragma once
#include <SFML\Graphics.hpp>

class Bullet
{
private:
    sf::CircleShape shape;
    sf::Vector2f direction;
    float speed;

public:
    Bullet(sf::Vector2f startPosition, sf::Vector2f dir);
    void update(float dt);
    void draw(sf::RenderWindow &window);
    sf::Vector2f getPosition() const;
};