# Star Wanderer - Asteroids Clone

A cross-platform C++ implementation of the classic Asteroids arcade game using SDL2 and an Entity Component System (ECS) architecture. The game features polygonal graphics, wrapping world boundaries, wave-based enemy spawning, and a full minimap system.

## Features

- **ECS Architecture**: Scalable and testable game architecture using Entity-Component-System pattern
- **Wave-Based Gameplay**: Progressive difficulty with asteroids and enemy spaceships
- **Wrapping World**: 3×3 screen world with edge-wrapping physics (no bounce)
- **Prerendered Shapes**: Efficient geometric rendering using cached textures
- **Minimap**: Real-time world overview showing all entities in bottom-right corner
- **Physics System**: Velocity-based movement with optional drag for coasting effect
- **Collision Detection**: Circle-based collision with damage system
- **Cross-Platform**: Support for Linux (primary) and Windows (via cross-compilation)

## Building

### Prerequisites

#### Ubuntu/Debian

```bash
sudo apt-get install cmake libsdl2-dev libsdl2-gfx-dev libglm-dev libgtest-dev
```

#### Fedora/RHEL

```bash
sudo dnf install cmake SDL2-devel SDL2_gfx-devel glm-devel gtest-devel
```

### Compilation

Using the provided build script:

```bash
chmod +x build.sh
./build.sh
```

Or manually:

```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --parallel $(nproc)
cd ..
```

### Running

```bash
./build/star-wanderer
```

## Game Controls

- **Arrow Keys Left/Right**: Rotate spaceship
- **Arrow Key Up**: Thrust/Accelerate
- **Spacebar**: Fire projectiles
- **ESC**: Exit game

## Architecture

### Core Components

- **ECS Foundation** (`include/core/ecs.h`):
  - `Entity`: Holds components
  - `Component`: Base class for all data
  - `System`: Base class for all logic
  - `World`: Manages entities and systems

### Component Types

- `TransformComponent`: Position, velocity, rotation
- `PhysicsComponent`: Mass, acceleration, drag
- `SpriteComponent`: Texture and rendering info
- `ColliderComponent`: Circle collision primitives
- `HealthComponent`: Damage tracking
- `WeaponComponent`: Fire rate and projectile properties
- `PlayerComponent`: Score and lives
- `AsteroidComponent`: Size and break behavior
- `EnemyComponent`: AI state and detection range
- `ProjectileComponent`: Owner tracking and lifetime

### Systems

- **PhysicsSystem**: Updates position/velocity with world wrapping
- **InputSystem**: Keyboard input handling for player control
- **CollisionSystem**: Circle-circle collision detection
- **RenderingSystem**: Draws entities and minimap using SDL2

### Game Managers

- **GameManager**: Wave progression, score tracking, entity lifecycle
- **EntityFactory**: Convenient entity creation
- **ShapeRenderer**: Prerendered texture management and drawing

## Game World

- World size: 3840×2160 pixels (3×3 screens of 1280×720 each)
- Entities wrap around edges without collision
- Camera follows player
- Minimap shows 1:10 scale overview

## Wave Progression

Waves increase in difficulty:

| Wave | Asteroids | Enemies |
|------|-----------|---------|
| 1    | 3         | 0       |
| 2    | 5         | 0       |
| 3    | 7         | 1       |
| 4    | 9         | 2       |
| ... | +2 each   | +1 each (after wave 2) |

## Unit Tests

```bash
./build/star-wanderer-tests
```

Tests cover:
- ECS entity/component management
- Physics system and world wrapping
- Collision detection
- Health and weapon systems
- Entity querying

## Design Patterns

- **Entity-Component-System (ECS)**: Flexible composition over inheritance
- **Factory Pattern**: `EntityFactory` for consistent entity creation
- **System Pattern**: Systems encapsulate discrete game logic
- **Query Pattern**: World provides type-safe entity queries

## Code Structure

```
star-wanderer/
├── CMakeLists.txt           # Build configuration
├── include/
│   ├── core/
│   │   └── ecs.h           # ECS foundation
│   ├── components/
│   │   └── components.h    # All component types
│   ├── systems/
│   │   ├── physics_system.h
│   │   ├── input_system.h
│   │   ├── collision_system.h
│   │   └── rendering_system.h
│   ├── game/
│   │   ├── game.h
│   │   ├── game_manager.h
│   │   └── entity_factory.h
│   └── utils/
│       └── shape_renderer.h
├── src/
│   ├── main.cpp
│   ├── game.cpp
│   ├── *.cpp               # System and manager implementations
│   └── shape_renderer.cpp
├── tests/
│   └── test_ecs.cpp       # Unit tests
├── assets/                 # Game assets (currently empty)
└── build.sh              # Build script
```

## Future Enhancements

- [ ] Main menu system (Start, Options, Quit)
- [ ] Keyboard configuration UI
- [ ] Pause menu
- [ ] Sound effects and background music (SDL_mixer)
- [ ] Asteroid break-into-pieces physics
- [ ] Enemy AI patterns (patrol, tracking)
- [ ] Particle effects on destruction
- [ ] Polygon collision detection (AABB, SAT)
- [ ] Power-ups (rapid fire, shield, etc.)
- [ ] Game state persistence (high scores)
- [ ] Android/iOS mobile port
- [ ] Networking multiplayer support

## License

MIT License - See LICENSE file for details

## Author

Mauro Blonné - 2025
