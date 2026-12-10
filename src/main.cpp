#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Zombie.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Zombie Survival");
    window.setFramerateLimit(60);

    Player player;
    Zombie zombie(sf::Vector2f(100, 100));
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
        window.clear(sf::Color::Black);
        player.draw(window);
        zombie.draw(window);
        window.display();
    }
    return 0;
}