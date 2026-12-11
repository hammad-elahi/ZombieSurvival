#include <SFML/Graphics.hpp>
#include <math.h>
#include <vector>
#include "Player.h"
#include "Zombie.h"
#include "HUD.h"
#include "Bullet.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Zombie Survival");
    window.setFramerateLimit(60);

    Player player;
    Zombie zombie(sf::Vector2f(100, 100));
    HUD hud;
    sf::Clock clock;
    std::vector<Bullet> bullets;
    float fireDelay = 0.6f;
    float fireTimer = 0.f;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        player.update(dt);

        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        zombie.setTarget(player.getPosition());
        zombie.update(dt);
        zombie.attack(player, dt);

        hud.update(player.getHealth());

        sf::Vector2f direction = mousePos - player.getPosition();
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        direction /= length;
        sf::Vertex laser[] = {
            sf::Vertex(player.getPosition(), sf::Color::Red),
            sf::Vertex(player.getPosition() + direction * 600.f, sf::Color::Red)};

        fireTimer -= dt;
        if (player.wantsToShoot() && fireTimer <= 0.f)
        {
            bullets.push_back(Bullet(player.getPosition(), direction));
            fireTimer = fireDelay;
        }

        for (int i = 0; i < bullets.size(); i++)
        {
            bullets[i].update(dt);
        }

        window.clear(sf::Color::Black);

        player.draw(window);
        zombie.draw(window);
        hud.draw(window);
        window.draw(laser, 2, sf::Lines);

        for (int i = 0; i < bullets.size(); i++)
        {
            bullets[i].draw(window);
        }

        window.display();
    }
    return 0;
}