#include <iostream>
#include <SFML/Graphics.hpp>
#include <math.h>
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Zombie.h"
#include "HUD.h"
#include "Bullet.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Zombie Survival");
    window.setFramerateLimit(60);

    Player player;
    HUD hud;
    sf::Clock clock;
    std::vector<Bullet> bullets;
    std::vector<std::unique_ptr<Zombie>> zombies;
    float fireDelay = 0.3f;
    float fireTimer = 0.f;
    sf::CircleShape dot(4.f);
    dot.setOrigin(4.f, 4.f);
    dot.setFillColor(sf::Color::White);
    int wave = 0;
    std::srand(std::time(nullptr));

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

        for (int i = 0; i < zombies.size(); i++)
        {
            if (zombies[i]->isAlive())
            {
                zombies[i]->setTarget(player.getPosition());
                zombies[i]->update(dt);
                zombies[i]->attack(player, dt);
            }
        }

        hud.update(player.getHealth());

        sf::Vector2f direction = mousePos - player.getPosition();
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        direction /= length;

        float laserLen = 800.f;
        bool laserHit = false;
        for (int i = 0; i < zombies.size(); i++)
        {
            sf::Vector2f toZombie = zombies[i]->getPosition() - player.getPosition();
            float along = toZombie.x * direction.x + toZombie.y * direction.y;

            float sideSq = toZombie.x * toZombie.x + toZombie.y * toZombie.y - along * along;
            if (zombies[i]->isAlive() && along > 0 && sideSq <= 20.f * 20.f)
            {
                float hitDist = along - std::sqrt(20.f * 20.f - sideSq);
                if (hitDist < laserLen)
                {
                    laserLen = hitDist;
                    laserHit = true;
                }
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
            sf::Vector2f b = bullets[i].getPosition();
            if (b.x < 0 || b.x > 1280 || b.y < 0 || b.y > 720)
            {
                bullets.erase(bullets.begin() + i);
                i--;
                continue;
            }

            for (int j = 0; j < zombies.size(); j++)
            {
                sf::Vector2f diff = bullets[i].getPosition() - zombies[j]->getPosition();
                float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
                if (zombies[j]->isAlive() && dist <= 25)
                {
                    zombies[j]->takeDamage(25.f);
                    bullets.erase(bullets.begin() + i);
                    i--;
                    break;
                }
            }
        }
        for (int i = 0; i < zombies.size(); i++)
        {
            if (!zombies[i]->isAlive())
            {
                zombies.erase(zombies.begin() + i);
                i--;
            }
        }

        if (zombies.size() == 0)
        {
            wave++;
            std::cout << "wave " << wave << "\n";

            int count = 5 + (wave - 1) * 2;

            for (int i = 0; i < count; i++)
            {
                int side = rand() % 4;
                float x = 0;
                float y = 0;

                if (side == 0)
                {
                    x = -30;
                    y = rand() % 720;
                }

                if (side == 1)
                {
                    x = 1310;
                    y = rand() % 720;
                }
                if (side == 2)
                {
                    x = rand() % 1280;
                    y = -30;
                }
                if (side == 3)
                {
                    x = rand() % 1280;
                    y = 750;
                }

                zombies.push_back(std::make_unique<Zombie>(sf::Vector2f(x, y)));
            }
        }
        window.clear(sf::Color::Black);

        player.draw(window);

        for (int i = 0; i < zombies.size(); i++)
        {
            if (zombies[i]->isAlive())
                zombies[i]->draw(window);
        }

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