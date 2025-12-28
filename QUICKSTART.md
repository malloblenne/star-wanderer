# Quick Start Guide - Star Wanderer

## Installation & First Run (Ubuntu/Debian)

### 1. Install Dependencies
```bash
sudo apt-get update
sudo apt-get install cmake libsdl2-dev libglm-dev libgtest-dev
```

### 2. Build the Game
```bash
cd ~/private/workspace/star-wanderer
chmod +x build.sh
./build.sh
```

### 3. Run the Game
```bash
./build/star-wanderer
```

## Game Controls

| Key | Action |
|-----|--------|
| `←` / `→` Arrow Keys | Rotate spaceship |
| `↑` Arrow Key | Thrust / Accelerate |
| `Spacebar` | Fire projectiles |
| `Esc` | Exit game |

## Game Objectives

1. **Destroy Asteroids**: Fire your spaceship to break down asteroids
2. **Survive Waves**: Each wave spawns more asteroids and eventually enemy ships
3. **Maximize Score**: Gain +10 points for each asteroid/enemy destroyed
4. **Keep Your Lives**: You have 3 lives; colliding with obstacles costs lives

## Gameplay Tips

- Your spaceship has momentum - it continues moving after you stop thrusting
- Asteroids wrap around screen edges - use this to escape!
- Watch the minimap (bottom-right) to track enemies across the 3×3 world
- Destroy all asteroids in a wave to advance to the next level
- Each wave gets progressively harder

## Minimap Legend

- **Green Dot**: Your spaceship
- **Orange Dots**: Asteroids
- **Red Dots**: Enemy ships

## Run Unit Tests

```bash
./build/star-wanderer-tests
```

This runs 15 comprehensive tests covering:
- Entity Component System (ECS)
- Physics simulation
- Collision detection
- Component management

## Build Variants

### Debug Build (Default)
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

### Release Build (Optimized)
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

## Project Structure at a Glance

```
Include Headers:
- core/ecs.h → Entity Component System foundation
- components/components.h → All game data types
- systems/*_system.h → Game logic (Physics, Input, Collision, Rendering)
- game/game.h → Main game loop orchestrator

Source Code:
- src/main.cpp → Entry point
- src/game.cpp → Game loop and collision response
- src/*_system.cpp → System implementations
- src/entity_factory.cpp → Entity creation
- src/game_manager.cpp → Game state and waves
```

## Troubleshooting

### Build Fails with "SDL2 not found"
```bash
# Install SDL2
sudo apt-get install libsdl2-dev

# Or use pkg-config to verify
pkg-config --exists sdl2 && echo "SDL2 found" || echo "SDL2 NOT found"
```

### Build Fails with "glm not found"
```bash
sudo apt-get install libglm-dev
```

### Tests Don't Build
```bash
# Install Google Test development package
sudo apt-get install libgtest-dev

# Tests are optional - build will succeed without them
```

### Game Runs but No Graphics
- Ensure SDL2 was properly installed
- Check that your video driver supports OpenGL (most modern systems do)
- Try running in a different terminal or X session

## Next Steps for Development

The project is designed to be extended. Some ideas:

1. **Add Main Menu**: Implement UI with Start/Options/Quit screens
2. **Keyboard Config**: Let players rebind controls
3. **Sound Effects**: Add SDL_mixer for audio
4. **Power-ups**: Implement shield, rapid fire, slow-motion
5. **Better Enemy AI**: Currently enemies spawn but don't hunt player
6. **Particle Effects**: Visual explosions when asteroids break
7. **High Score Persistence**: Save scores to file
8. **Difficulty Modes**: Easy/Normal/Hard with different asteroid counts

## Architecture Quick Reference

**Game Loop (60 FPS):**
1. Handle SDL events (quit, etc.)
2. Update physics (move entities with velocity)
3. Update input (read keyboard)
4. Update collision (detect/resolve)
5. Render everything + minimap

**Entity Lifecycle:**
1. Entity created (factory)
2. Components added (transform, physics, sprite, etc.)
3. Systems query and update components
4. Collision damage updates health
5. Dead entities deactivated and removed

**World Coordinates:**
- Range: 0 to 3840 (x), 0 to 2160 (y)
- Entities wrap when they leave boundaries
- Camera follows player, shows 1280×720 viewport

## Getting Help

Refer to:
- `README.md` - Full documentation
- `IMPLEMENTATION.md` - Technical deep-dive
- Source code comments - Inline documentation
- Unit tests (`tests/test_ecs.cpp`) - Working examples

Enjoy playing Star Wanderer! 🚀
