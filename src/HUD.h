#pragma once
#include <SFML/Graphics.hpp>

class HUD
{
private:
    sf::RectangleShape healthBackground;
    sf::RectangleShape healthFill;

public:
    HUD();
    void update(float health);
    void draw(sf::RenderWindow &window);
};