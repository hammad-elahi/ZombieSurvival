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

## Day 4 (Fri, Dec 11): about 3 hours 
- Added walls so the player can't leave the 1280x720 window (clamping the position)
- Mouse position through `mapPixelToCoords`, so aiming still works when the window is maximized
- Made a red laser line from the player toward the mouse, always the same length (subtract positions, measure the length, divide to get a 1-long arrow, multiply by 800)
- Wrote the `Bullet` class (shape, direction, speed 1500) and `Player::wantsToShoot()` for the left mouse button
- Shooting works now: fire cooldown timer, bullets stored in a `std::vector<Bullet>`

## Day 5 (Sun, Dec 13): about 2 hours
- Added `getPosition()` to `Bullet` and `Zombie`
- Bullets now hit the zombie (distance between centers <= 25, which is the bullet radius plus the zombie radius), take 25 health, and get erased with `i--`
- A dead zombie now disappears, stops chasing and attacking, and stops eating bullets (all three use `isAlive()`)
- Bugs I hit: the ghost zombie still hurting me, the "hungry" dead zombie swallowing bullets, a typo (`+` instead of `*`) that broke the zombie's vertical chase
- The laser now stops at the zombie and shows a dot where it hits (dot product for "how far forward", Pythagoras for "how far off the line")
- Player starts in the middle of the screen
- Friend is looking for free assets (sprites, sounds, music) and keeping a list of licenses

**Concepts:** projection (dot product), erasing from a vector inside a loop, `&&`, `Character&` passed by reference.

## Day 6 (Tue, Dec 15): about 2 hours
- Planned the presentation split by files (who explains which classes)
- Moved zombies into `std::vector<std::unique_ptr<Zombie>>` (why not a plain vector: slicing kills polymorphism)
- Loops over the list: draw, update, attack
- Bullets now check every zombie (nested loop: `i` for bullets, `j` for zombies, `break` after a hit)
- The laser now stops at the nearest zombie in the list
- Bugs I made: `for (int i = 0; zombies.size(); i++)` (missing `i <`), and mixing `i` and `j` in nested loops
- Removed the old single zombie

## Day 7 (Wed, Dec 16): about 3.5 hours
- Bullets that leave the screen get erased, and dead zombies get erased from the list
- Waves: when no zombies are left, the next wave spawns, with zombies coming from random sides outside the window
- Moved the game loop out of `main` into a `Game` class

## Day 8 (Thu, Dec 17): about 2 hours
- Finished `Game` (`main` is just `Game game; game.run();`) and made a `WaveManager` class for spawning
- Zombie vs zombie and zombie vs player collision (the zombie backs off, so the player never gets dragged)
- Fixed zombies not attacking: the `touching` distance was too tight
- Game states: Menu, Playing, GameOver (space starts, R restarts)

**Concepts:** composition (`Game` has everything), `enum class`, circle collision, `rand()` and `srand()`, erasing from a vector inside a loop.

## Next
Menu and game over screens, the overloaded `Zombie` constructor, then Fast and Tank zombies.