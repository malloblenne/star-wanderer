#include "systems/input_system.h"
#include <SDL2/SDL.h>
#include <glm/glm.hpp>
#include <cmath>

// Constants for spaceship controls
const float SPACESHIP_ACCELERATION = 400.0f;
const float SPACESHIP_MAX_VELOCITY = 300.0f;
const float SPACESHIP_ROTATION_SPEED = 5.0f;

void InputSystem::update(float delta_time) {
    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    // Find and update player
    auto players = m_world->get_entities_with_component<PlayerComponent>();
    if (!players.empty()) {
        handle_player_input(players[0]);
    }
}

void InputSystem::handle_player_input(Entity* player) {
    if (!player || !player->has_component<TransformComponent>()) {
        return;
    }

    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    auto* transform = player->get_component<TransformComponent>();
    auto* physics = player->get_component<PhysicsComponent>();

    if (!physics) return;

    // Keyboard input handling
    if (keys[SDL_SCANCODE_LEFT]) {
        transform->rotation -= SPACESHIP_ROTATION_SPEED * 0.016f; // Assuming ~60fps
    }
    if (keys[SDL_SCANCODE_RIGHT]) {
        transform->rotation += SPACESHIP_ROTATION_SPEED * 0.016f;
    }

    // Forward thrust
    if (keys[SDL_SCANCODE_UP]) {
        float cos_rot = std::cos(transform->rotation);
        float sin_rot = std::sin(transform->rotation);
        
        glm::vec2 acceleration_dir(cos_rot, sin_rot);
        physics->acceleration = acceleration_dir * SPACESHIP_ACCELERATION;

        // Clamp velocity to max
        float velocity_mag = glm::length(transform->velocity);
        if (velocity_mag > SPACESHIP_MAX_VELOCITY) {
            transform->velocity = glm::normalize(transform->velocity) * SPACESHIP_MAX_VELOCITY;
        }
    }

    // Shoot
    if (keys[SDL_SCANCODE_SPACE]) {
        if (player->has_component<WeaponComponent>()) {
            auto* weapon = player->get_component<WeaponComponent>();
            if (weapon->can_fire()) {
                // Fire event - will be handled by game manager
                weapon->fire();
            }
        }
    }
}
