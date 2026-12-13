#include <iostream>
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
    sf::CircleShape dot(4.f);
    dot.setOrigin(4.f, 4.f);
    dot.setFillColor(sf::Color::White);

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

        if (zombie.isAlive())
        {
            zombie.setTarget(player.getPosition());
            zombie.update(dt);
            zombie.attack(player, dt);
        }

        hud.update(player.getHealth());

        sf::Vector2f direction = mousePos - player.getPosition();
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        direction /= length;
        sf::Vector2f toZombie = zombie.getPosition() - player.getPosition();
        float along = toZombie.x * direction.x + toZombie.y * direction.y;
        float laserLen = 800.f;
        bool laserHit = false;
        float sideSq = toZombie.x * toZombie.x + toZombie.y * toZombie.y - along * along;
        if (zombie.isAlive() && along > 0 && sideSq <= 20.f * 20.f)
        {
            float hitDist = along - std::sqrt(20.f * 20.f - sideSq);
            if (hitDist < laserLen)
            {
                laserLen = hitDist;
                laserHit = true;
            }
        }
        dot.setPosition(player.getPosition() + direction * laserLen);
        sf::Vertex laser[] = {
            sf::Vertex(player.getPosition(), sf::Color::Red),
            sf::Vertex(player.getPosition() + direction * laserLen, sf::Color::Red)};

        fireTimer -= dt;
        if (player.wantsToShoot() && fireTimer <= 0.f)
        {
            bullets.push_back(Bullet(player.getPosition(), direction));
            fireTimer = fireDelay;
        }

        for (int i = 0; i < bullets.size(); i++)
        {
            bullets[i].update(dt);
            sf::Vector2f diff = bullets[i].getPosition() - zombie.getPosition();
            float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
            if (zombie.isAlive() && dist <= 25)
            {
                zombie.takeDamage(25.f);
                bullets.erase(bullets.begin() + i);
                i--;
            }
        }

        window.clear(sf::Color::Black);

        player.draw(window);
        if (zombie.isAlive())
            zombie.draw(window);
        hud.draw(window);
        window.draw(laser, 2, sf::Lines);

        for (int i = 0; i < bullets.size(); i++)
        {
            bullets[i].draw(window);
        }

        if (laserHit)
            window.draw(dot);

        window.display();
    }
    return 0;
}