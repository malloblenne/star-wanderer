#pragma once

#include <SDL2/SDL.h>
#include <memory>
#include <string>

// Forward declarations
class World;
class GameManager;
class PhysicsSystem;
class InputSystem;
class CollisionSystem;
class RenderingSystem;
class Entity;

class Game {
public:
    Game(int width = 1280, int height = 720, const std::string& title = "Star Wanderer");
    ~Game();

    // Initialize the game
    bool init();

    // Main game loop
    void run();

    // Shutdown
    void shutdown();

private:
    int m_window_width;
    int m_window_height;
    std::string m_window_title;
    bool m_running;
    float m_target_fps;

    SDL_Window* m_window;
    SDL_Renderer* m_renderer;

    std::unique_ptr<World> m_world;
    std::unique_ptr<GameManager> m_game_manager;
    std::unique_ptr<PhysicsSystem> m_physics_system;
    std::unique_ptr<InputSystem> m_input_system;
    std::unique_ptr<CollisionSystem> m_collision_system;
    std::unique_ptr<RenderingSystem> m_rendering_system;

    Entity* m_player;

    // Game loop phases
    void handle_events();
    void update(float delta_time);
    void render();
    void handle_collisions();
};
