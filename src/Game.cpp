#include "Game.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>

Game::Game() : window(sf::VideoMode(1280, 720), "Zombie Survival"), dot(4.f)
{
    window.setFramerateLimit(60);
    dot.setOrigin(4.f, 4.f);
    dot.setFillColor(sf::Color::White);
    std::srand(std::time(nullptr));
}

void Game::run()
{
    while (window.isOpen())
    {
        // time since last frame, so speed is the same on any PC
        float dt = clock.restart().asSeconds();

        sf::Event event;
        // check if the player closed the window
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // menu screen: wait for space, then start playing
        if (state == GameState::Menu)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
                state = GameState::Playing;

            window.clear(sf::Color::Black);
            window.display();
            continue;
        }

        // game over screen: press R to play again
        if (state == GameState::GameOver)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
            {
                player = Player();
                zombies.clear();
                bullets.clear();
                waveManager = WaveManager();
                fireTimer = 0.f;
                state = GameState::Playing;
            }

            window.clear(sf::Color::Black);
            window.display();
            continue;
        }

        // move the player (WASD)
        player.update(dt);

        // where the mouse is in the window, used for aiming
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        // go through every zombie: chase the player and attack if touching
        for (int i = 0; i < zombies.size(); i++)
        {
            if (zombies[i]->isAlive())
            {
                zombies[i]->setTarget(player.getPosition());
                zombies[i]->update(dt);
                zombies[i]->attack(player, dt);

                // zombie backs off if it overlaps the player, the player stays put
                zombies[i]->pushAwayFrom(player.getPosition(), 55.f);
            }
        }

        // zombies push each other apart so they don't stack (2 x radius 20 = 40)
        for (int i = 0; i < zombies.size(); i++)
        {
            for (int j = 0; j < zombies.size(); j++)
            {
                if (i != j && zombies[i]->isAlive() && zombies[j]->isAlive())
                    zombies[i]->pushAwayFrom(zombies[j]->getPosition(), 40.f);
            }
        }

        // keep the health bar in sync with the player's health
        hud.update(player.getHealth());

        // player died, so switch to the game over screen
        if (player.getHealth() <= 0)
            state = GameState::GameOver;

        // aim: arrow from player to mouse, length 1
        sf::Vector2f direction = mousePos - player.getPosition();
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        direction /= length;

        // laser stops at the closest zombie in its way
        float laserLen = 800.f;
        bool laserHit = false;
        for (int i = 0; i < zombies.size(); i++)
        {
            sf::Vector2f toZombie = zombies[i]->getPosition() - player.getPosition();
            float along = toZombie.x * direction.x + toZombie.y * direction.y;
            float sideSq = toZombie.x * toZombie.x + toZombie.y * toZombie.y - along * along;

            if (zombies[i]->isAlive() && along > 0 && sideSq <= 20.f * 20.f)
            {
                // distance to the zombie's edge, not its center
                float hitDist = along - std::sqrt(20.f * 20.f - sideSq);
                if (hitDist < laserLen)
                {
                    laserLen = hitDist;
                    laserHit = true;
                }
            }
        }

        // red line and white dot at the end
        dot.setPosition(player.getPosition() + direction * laserLen);
        sf::Vertex laser[] = {
            sf::Vertex(player.getPosition(), sf::Color::Red),
            sf::Vertex(player.getPosition() + direction * laserLen, sf::Color::Red)};

        // shoot while holding left click, one bullet per fireDelay
        fireTimer -= dt;
        if (player.wantsToShoot() && fireTimer <= 0.f)
        {
            bullets.push_back(Bullet(player.getPosition(), direction));
            fireTimer = fireDelay;
        }

        // move every bullet, delete it if it leaves the screen or hits a zombie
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

        // delete zombies that died so the list only has live ones
        for (int i = 0; i < zombies.size(); i++)
        {
            if (!zombies[i]->isAlive())
            {
                zombies.erase(zombies.begin() + i);
                i--;
            }
        }

        // when no zombies are left, start the next wave
        if (zombies.size() == 0)
            waveManager.spawnWave(zombies);

        // draw everything, later things cover earlier ones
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

        // white dot only when the laser hit a zombie
        if (laserHit)
            window.draw(dot);

        window.display();
    }
}