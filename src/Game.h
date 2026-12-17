#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Player.h"
#include "Zombie.h"
#include "HUD.h"
#include "Bullet.h"
#include "WaveManager.h"

enum class GameState
{
    Menu,
    Playing,
    GameOver
};

class Game
{
private:
    GameState state = GameState::Menu;
    sf::RenderWindow window;
    HUD hud;
    Player player;
    std::vector<std::unique_ptr<Zombie>> zombies;
    sf::Clock clock;
    std::vector<Bullet> bullets;
    sf::CircleShape dot;
    WaveManager waveManager;
    float fireDelay = 0.6f;
    float fireTimer = 0.f;

public:
    Game();
    void run();
};