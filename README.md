# LightYears

A work-in-progress 2D space shooter and game engine written in C++20.

This project is based on the Udemy course [Complete Game Development Series 04: Making a Game with C++](https://www.udemy.com/course/complete-game-development-series-04-making-a-game-with-c/).

The implementation does not strictly follow the course. The architecture and features are adapted as I learn and experiment.

## Project Structure

The project is divided into two main parts:

- `LightYearsEngine` — reusable engine systems such as application management, levels, actors, asset handling, timers, particles, and physics.
- `LightYearsGame` — game-specific systems such as the player, enemies, weapons, bullets, gameplay components, levels, and visual effects.

## Features

- 2D rendering and audio
- Entity and actor-based game architecture
- Box2D physics integration
- JSON-based asset path configuration
- Interfaces for polymorphism and modularity
- Bullet pooling for reusable bullet instances
- Particle and explosion visual effects
- Separate engine and game modules

## Dependencies

The project uses:

- C++20
- CMake 3.31.6 or newer
- Ninja
- SFML 3.0.0
- Box2D 3.1.1
- nlohmann/json 3.11.3

Dependencies are downloaded automatically by CMake through `FetchContent`.

## Building

From the project root, configure the project:

```bash
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Debug
```

Then build it:

```bash
cmake --build out
```

The build process copies the required game assets and `assets.json` file beside the game executable.

## Running

After a successful build, run the generated `LightYearsGame` executable from its build output directory.

The exact executable location depends on the generator and platform being used.

## Development Notes

This is an educational and experimental project. Some systems are intentionally being designed and redesigned while I improve my C++ knowledge.

The bullet pool was introduced to reuse a fixed number of bullet objects instead of repeatedly modifying the level's actor collection. This may be more complex than necessary for a game of this size, but it provides an opportunity to explore object lifecycles, ownership, and performance trade-offs.

The project also uses standard algorithms and interfaces where appropriate to improve my understanding of modern C++ and modular design.

## Current Limitations

- The project is still under active development.
- Some systems may have unnecessary coupling.
- Architecture and responsibilities are still being refined.
- Debugging can become more difficult as new abstractions are introduced.
- Cross-platform setup may require additional configuration.

## License and Assets

Third-party assets are located in:

```text
LightYearsGame/assets/SpaceShooterRedux
```

See the included `license.txt` file for the relevant asset license information.

## Status

This project is not production-ready and is primarily intended for learning, experimentation, and continued development.
