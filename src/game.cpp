#include "game/game.h"
#include "core/ecs.h"
#include "systems/physics_system.h"
#include "systems/input_system.h"
#include "systems/collision_system.h"
#include "systems/rendering_system.h"
#include "game/game_manager.h"
#include "game/entity_factory.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <algorithm>
#include <cmath>

Game::Game(int width, int height, const std::string& title)
    : m_window_width(width), m_window_height(height), m_window_title(title),
      m_running(false), m_target_fps(60.0f), m_window(nullptr), m_renderer(nullptr),
      m_player(nullptr) {}

Game::~Game() {
    shutdown();
}

bool Game::init() {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return false;
    }

    // Create window
    m_window = SDL_CreateWindow(m_window_title.c_str(),
                               SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED,
                               m_window_width, m_window_height,
                               SDL_WINDOW_SHOWN);

    if (!m_window) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    // Create renderer
    m_renderer = SDL_CreateRenderer(m_window, -1,
                                   SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!m_renderer) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(m_window);
        SDL_Quit();
        return false;
    }

    // Initialize ECS World
    m_world = std::make_unique<World>();

    // Create systems
    m_physics_system = std::make_unique<PhysicsSystem>(m_world.get());
    m_input_system = std::make_unique<InputSystem>(m_world.get());
    m_collision_system = std::make_unique<CollisionSystem>(m_world.get());
    m_rendering_system = std::make_unique<RenderingSystem>(m_renderer, m_world.get());

    // Add systems to world
    m_world->add_system(std::move(m_physics_system));
    m_world->add_system(std::move(m_input_system));
    m_world->add_system(std::move(m_collision_system));

    // Create game manager
    m_game_manager = std::make_unique<GameManager>(m_world.get());

    // Create player
    EntityFactory factory(m_world.get());
    m_player = factory.create_player(glm::vec2(WorldConstants::WORLD_WIDTH / 2.0f,
                                               WorldConstants::WORLD_HEIGHT / 2.0f));
    m_game_manager->set_player(m_player);

    // Start new game
    m_game_manager->start_new_game();

    m_running = true;
    return true;
}

void Game::run() {
    if (!init()) {
        return;
    }

    Uint32 last_time = SDL_GetTicks();
    float max_delta_time = 0.016f; // Cap delta time to ~60fps frame

    while (m_running) {
        Uint32 current_time = SDL_GetTicks();
        float delta_time = std::min((current_time - last_time) / 1000.0f, max_delta_time);
        last_time = current_time;

        handle_events();
        update(delta_time);
        handle_collisions();
        render();
    }

    shutdown();
}

void Game::shutdown() {
    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }
    SDL_Quit();
}

void Game::handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                m_running = false;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    m_running = false;
                }
                break;
            default:
                break;
        }
    }
}

void Game::update(float delta_time) {
    // Update game manager (wave progression)
    m_game_manager->update_wave(delta_time);

    // Update all systems
    m_world->update(delta_time);

    // Update weapon cooldowns
    auto weapon_entities = m_world->get_entities_with_component<WeaponComponent>();
    for (auto entity : weapon_entities) {
        auto* weapon = entity->get_component<WeaponComponent>();
        weapon->update(delta_time);
    }

    // Handle projectile spawning from weapons
    if (m_player && m_player->has_component<WeaponComponent>()) {
        auto* weapon = m_player->get_component<WeaponComponent>();
        const Uint8* keys = SDL_GetKeyboardState(nullptr);
        if (keys[SDL_SCANCODE_SPACE] && weapon->can_fire()) {
            weapon->fire();
            // Spawn projectile
            auto* transform = m_player->get_component<TransformComponent>();
            if (transform) {
                float cos_rot = std::cos(transform->rotation);
                float sin_rot = std::sin(transform->rotation);
                glm::vec2 projectile_vel(cos_rot * weapon->projectile_speed,
                                        sin_rot * weapon->projectile_speed);
                EntityFactory factory(m_world.get());
                factory.create_projectile(transform->position, projectile_vel,
                                         m_player->get_id(), weapon->projectile_damage);
            }
        }
    }

    // Remove dead entities
    auto entities = m_world->get_active_entities();
    for (auto entity : entities) {
        if (entity->has_component<HealthComponent>()) {
            auto* health = entity->get_component<HealthComponent>();
            if (!health->is_alive) {
                m_game_manager->on_entity_destroyed(entity->get_id());
                entity->set_active(false);
            }
        }
    }
}

void Game::handle_collisions() {
    if (!m_collision_system) return;

    const auto& collisions = m_collision_system->get_collisions();
    
    for (const auto& collision : collisions) {
        Entity* entity_a = m_world->get_entity(collision.entity_a);
        Entity* entity_b = m_world->get_entity(collision.entity_b);

        if (!entity_a || !entity_b) continue;

        // Handle projectile hits
        if (entity_a->has_component<ProjectileComponent>() &&
            (entity_b->has_component<AsteroidComponent>() || entity_b->has_component<EnemyComponent>())) {
            auto* projectile = entity_a->get_component<ProjectileComponent>();
            auto* health_b = entity_b->get_component<HealthComponent>();
            if (health_b) {
                health_b->take_damage(projectile->damage);
                m_game_manager->add_score(10);
                entity_a->set_active(false);
            }
        } else if (entity_b->has_component<ProjectileComponent>() &&
                   (entity_a->has_component<AsteroidComponent>() || entity_a->has_component<EnemyComponent>())) {
            auto* projectile = entity_b->get_component<ProjectileComponent>();
            auto* health_a = entity_a->get_component<HealthComponent>();
            if (health_a) {
                health_a->take_damage(projectile->damage);
                m_game_manager->add_score(10);
                entity_b->set_active(false);
            }
        }

        // Handle player collision with asteroids/enemies
        if (entity_a->has_component<PlayerComponent>() &&
            (entity_b->has_component<AsteroidComponent>() || entity_b->has_component<EnemyComponent>())) {
            auto* player_health = entity_a->get_component<HealthComponent>();
            auto* other_health = entity_b->get_component<HealthComponent>();
            if (player_health && other_health) {
                player_health->take_damage(10.0f);
                other_health->take_damage(20.0f);
                if (!player_health->is_alive) {
                    m_game_manager->remove_life();
                }
            }
        } else if (entity_b->has_component<PlayerComponent>() &&
                   (entity_a->has_component<AsteroidComponent>() || entity_a->has_component<EnemyComponent>())) {
            auto* player_health = entity_b->get_component<HealthComponent>();
            auto* other_health = entity_a->get_component<HealthComponent>();
            if (player_health && other_health) {
                player_health->take_damage(10.0f);
                other_health->take_damage(20.0f);
                if (!player_health->is_alive) {
                    m_game_manager->remove_life();
                }
            }
        }
    }

    m_collision_system->clear_collisions();
}

void Game::render() {
    m_rendering_system->update(0.0f); // Rendering system doesn't use delta time for rendering
}
