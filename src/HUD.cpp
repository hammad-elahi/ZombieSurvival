#include "HUD.h"

HUD::HUD()
{
    healthBackground.setSize(sf::Vector2f(200, 20));
    healthBackground.setFillColor(sf::Color(90, 0, 0));
    healthBackground.setPosition(20, 20);

    healthFill.setSize(sf::Vector2f(200, 20));
    healthFill.setFillColor(sf::Color::Red);
    healthFill.setPosition(20, 20);
}

void HUD::draw(sf::RenderWindow &window)
{
    window.draw(healthBackground);
    window.draw(healthFill);
}

void HUD::update(float health)
{
    healthFill.setSize(sf::Vector2f(2.f * health, 20));
}