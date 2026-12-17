#include "WaveManager.h"
#include <iostream>
#include <cstdlib>

void WaveManager::spawnWave(std::vector<std::unique_ptr<Zombie>> &zombies)
{
    wave++;
    std::cout << "wave " << wave << "\n";

    // each wave has 2 more zombies than the last
    int count = 5 + (wave - 1) * 2;

    for (int i = 0; i < count; i++)
    {
        // pick a random side, spawn just outside the window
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