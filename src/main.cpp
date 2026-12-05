#include <SFML/Graphics.hpp>
using namespace sf;
int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "Zombie Survival");
    window.setFramerateLimit(60);

    sf::CircleShape circle(50);
    circle.setFillColor(sf::Color::Green);
    circle.setPosition(375, 275);

    sf::Clock clock;
    float speed = 200.f;
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            circle.move(speed * dt, 0);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            circle.move(-speed * dt, 0);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            circle.move(0, -speed * dt);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            circle.move(0, speed * dt);

        window.clear(sf::Color::Black);
        window.draw(circle);
        window.display();
    }
    return 0;
}