#include "game/entity_factory.h"
#include <glm/glm.hpp>

Entity* EntityFactory::create_player(const glm::vec2& position) {
    Entity* player = m_world->create_entity();

    player->add_component<TransformComponent>(position, glm::vec2(0.0f), 0.0f);
    player->add_component<PhysicsComponent>(glm::vec2(0.0f), 1.0f, 0.02f); // Small drag for coasting
    player->add_component<ColliderComponent>(ColliderComponent::Type::Circle, 16.0f, false);
    player->add_component<HealthComponent>(100.0f);
    player->add_component<WeaponComponent>(5.0f, 300.0f, 10.0f); // 5 shots/sec
    player->add_component<PlayerComponent>(3); // 3 lives
    player->add_component<SpriteComponent>("player", glm::vec4(0, 1, 0, 1), 1.0f, 10); // Green player

    return player;
}

Entity* EntityFactory::create_asteroid(const glm::vec2& position,
                                      const glm::vec2& velocity,
                                      AsteroidComponent::Size size) {
    Entity* asteroid = m_world->create_entity();

    float radius;
    float health;
    std::string texture_name;

    switch (size) {
        case AsteroidComponent::Size::Large:
            radius = 24.0f;
            health = 30.0f;
            texture_name = "asteroid_large";
            break;
        case AsteroidComponent::Size::Medium:
            radius = 16.0f;
            health = 20.0f;
            texture_name = "asteroid_medium";
            break;
        case AsteroidComponent::Size::Small:
            radius = 8.0f;
            health = 10.0f;
            texture_name = "asteroid_small";
            break;
    }

    asteroid->add_component<TransformComponent>(position, velocity, 0.0f);
    asteroid->add_component<PhysicsComponent>(glm::vec2(0.0f), 1.0f, 0.0f); // No drag for asteroids
    asteroid->add_component<ColliderComponent>(ColliderComponent::Type::Circle, radius, false);
    asteroid->add_component<HealthComponent>(health);
    asteroid->add_component<AsteroidComponent>(size, 2);
    asteroid->add_component<SpriteComponent>(texture_name, glm::vec4(1, 0.65f, 0, 1), 1.0f, 5); // Orange

    return asteroid;
}

Entity* EntityFactory::create_enemy(const glm::vec2& position,
                                   const glm::vec2& velocity) {
    Entity* enemy = m_world->create_entity();

    enemy->add_component<TransformComponent>(position, velocity, 0.0f);
    enemy->add_component<PhysicsComponent>(glm::vec2(0.0f), 1.0f, 0.01f);
    enemy->add_component<ColliderComponent>(ColliderComponent::Type::Circle, 16.0f, false);
    enemy->add_component<HealthComponent>(50.0f);
    enemy->add_component<WeaponComponent>(2.0f, 250.0f, 15.0f); // 2 shots/sec
    enemy->add_component<EnemyComponent>(300.0f); // 300 pixel detection range
    enemy->add_component<SpriteComponent>("enemy", glm::vec4(1, 0, 0, 1), 1.0f, 5); // Red

    return enemy;
}

Entity* EntityFactory::create_projectile(const glm::vec2& position,
                                        const glm::vec2& velocity,
                                        EntityID owner_id,
                                        float damage) {
    Entity* projectile = m_world->create_entity();

    projectile->add_component<TransformComponent>(position, velocity, 0.0f);
    projectile->add_component<PhysicsComponent>(glm::vec2(0.0f), 0.1f, 0.0f); // Very light
    projectile->add_component<ColliderComponent>(ColliderComponent::Type::Circle, 4.0f, true); // Trigger
    projectile->add_component<ProjectileComponent>(owner_id, damage, 5.0f); // 5 second lifetime
    projectile->add_component<SpriteComponent>("projectile", glm::vec4(0, 1, 1, 1), 1.0f, 8); // Cyan

    return projectile;
}

Entity* EntityFactory::create_particle(const glm::vec2& position,
                                      const glm::vec2& velocity,
                                      float lifetime,
                                      const glm::vec4& color) {
    Entity* particle = m_world->create_entity();

    particle->add_component<TransformComponent>(position, velocity, 0.0f);
    particle->add_component<PhysicsComponent>(glm::vec2(0.0f), 0.05f, 0.05f);
    particle->add_component<SpriteComponent>("circle", color, 0.5f, 1); // Small circle
    
    // Use health component to manage particle lifetime
    particle->add_component<HealthComponent>(lifetime);

    return particle;
}
