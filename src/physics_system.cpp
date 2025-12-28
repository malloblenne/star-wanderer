#include "systems/physics_system.h"
#include <glm/glm.hpp>

void PhysicsSystem::update(float delta_time) {
    // Get all entities with Transform and Physics components
    auto entities = m_world->get_entities_with_components<TransformComponent, PhysicsComponent>();
    
    for (auto entity : entities) {
        auto* transform = entity->get_component<TransformComponent>();
        auto* physics = entity->get_component<PhysicsComponent>();

        if (!transform || !physics) continue;

        // Apply acceleration to velocity
        transform->velocity += physics->acceleration * delta_time;

        // Apply drag/friction
        transform->velocity *= (1.0f - physics->drag);

        // Update position based on velocity
        transform->position += transform->velocity * delta_time;

        // Apply world wrapping
        apply_world_wrapping(transform->position);

        // Reset acceleration each frame (forces are applied per-frame)
        physics->acceleration = glm::vec2(0.0f);
    }
}

void PhysicsSystem::apply_world_wrapping(glm::vec2& position) {
    if (position.x < 0.0f) {
        position.x += WorldConstants::WORLD_WIDTH;
    } else if (position.x > WorldConstants::WORLD_WIDTH) {
        position.x -= WorldConstants::WORLD_WIDTH;
    }

    if (position.y < 0.0f) {
        position.y += WorldConstants::WORLD_HEIGHT;
    } else if (position.y > WorldConstants::WORLD_HEIGHT) {
        position.y -= WorldConstants::WORLD_HEIGHT;
    }
}
