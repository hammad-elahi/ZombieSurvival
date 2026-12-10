# Zombie Survival: Progress Log

## Day 1 (Sat, Dec 5): 1.5 hours
Setup day.
- Checked my compiler (g++ from MSYS2 MinGW-w64), installed CMake, and installed `make` through pacman
- Made the project folders (`ZombieSurvival`, `src`, `assets`) and empty .h/.cpp files for all the planned classes
- Wrote `CMakeLists.txt` so CMake downloads and builds SFML 2.6.2 by itself
- Opened my first SFML window and learned the game loop (events, clear, draw, display)
- Drew a green circle and moved it with WASD
- Added a 60 FPS limit, then delta time with `sf::Clock` so speed is the same on any PC
- Made a Git repo, added `.gitignore` for the build folder, and published it to GitHub

## Day 2 (Wed, Dec 9): 3.5 hours
First real OOP work.
- Added my friend as a collaborator and started setting up his laptop (CMake and make done, Git still needed)
- Moved the circle into a `Player` class (private shape, constructor, `update`, `draw`)
- Wrote an abstract `Character` base class: protected health and speed, pure virtual `update` and `draw`, virtual destructor, `takeDamage`, `isAlive`, getters
- Made `Player` inherit from `Character` (constructor calling the parent, `override`)
- Cleaned up `Character`: initializer list, simpler `takeDamage`, `= default` destructor
- Wrote the `Zombie` class and made it chase the player (direction vector, normalize, move by speed * dt)
- Bugs I fixed: top-left corner vs center (`setOrigin`), jittering when touching (stop distance), and a `+` that should have been `*` in my distance formula
- Added `getPosition()` to `Player` so the zombie knows where to go

**OOP concepts used so far:** encapsulation, composition, inheritance, abstraction, polymorphism (`virtual`/`override`), virtual destructor, constructors with initializer lists, references.

## Day 3 (Thu, Dec 10): about 1h15 in the evening, plus friend's setup at uni
- Got my friend's laptop building the project: installed Git, fixed a stuck CMake configure (uni WiFi was too slow to download SFML, so we used a phone hotspot)
- Made the window bigger (1280x720)
- Zombie now stores whether it's touching the player (`touching`) and has an attack timer
- Wrote `Zombie::attack(Character& victim, float dt)`: one hit per second while touching, using `takeDamage`
- Built the `HUD` class: a health bar from two rectangles, resized from the player's health
- Added `getHealth()` use in `main` to feed the bar

**Concepts:** passing a base class by reference (`Character&`), a timer built from `dt`, `RectangleShape`, the draw order of shapes, a class that only draws things (HUD).

## Next
Bullets: mouse aiming, a `Bullet` class, a `vector` of bullets.