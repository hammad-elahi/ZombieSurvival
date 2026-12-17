cmake_minimum_required(VERSION 3.16)
project(ZombieSurvival LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.2
    GIT_SHALLOW ON)
set(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(SFML)

add_executable(ZombieSurvival src/main.cpp src/Player.cpp src/Character.cpp src/Zombie.cpp src/HUD.cpp src/Bullet.cpp src/Game.cpp src/WaveManager.cpp)
target_link_libraries(ZombieSurvival PRIVATE sfml-graphics sfml-window sfml-system)