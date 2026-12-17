#pragma once
#include <vector>
#include <memory>
#include "Zombie.h"

class WaveManager
{
private:
    int wave = 0;

public:
    void spawnWave(std::vector<std::unique_ptr<Zombie>> &zombies);
};