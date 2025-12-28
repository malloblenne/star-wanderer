#pragma once

#include "core/ecs.h"
#include "components/components.h"
#include <glm/glm.hpp>

// Factory for creating game entities
class EntityFactory {
public:
    explicit EntityFactory(World* world) : m_world(world) {}

    // Create player spaceship
    Entity* create_player(const glm::vec2& position);

    // Create asteroid
    Entity* create_asteroid(const glm::vec2& position,
                           const glm::vec2& velocity,
                           AsteroidComponent::Size size);

    // Create enemy spaceship
    Entity* create_enemy(const glm::vec2& position,
                        const glm::vec2& velocity);

    // Create projectile/bullet
    Entity* create_projectile(const glm::vec2& position,
                             const glm::vec2& velocity,
                             EntityID owner_id,
                             float damage);

    // Create particle effect (simple circle)
    Entity* create_particle(const glm::vec2& position,
                           const glm::vec2& velocity,
                           float lifetime,
                           const glm::vec4& color);

private:
    World* m_world;
};
