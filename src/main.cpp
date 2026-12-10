#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Zombie.h"
#include "HUD.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Zombie Survival");
    window.setFramerateLimit(60);

    Player player;
    Zombie zombie(sf::Vector2f(100, 100));
    HUD hud;
    sf::Clock clock;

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
        zombie.setTarget(player.getPosition());
        zombie.update(dt);
        zombie.attack(player, dt);
        hud.update(player.getHealth());
        window.clear(sf::Color::Black);
        player.draw(window);
        zombie.draw(window);
        hud.draw(window);
        window.display();
    }
    return 0;
}