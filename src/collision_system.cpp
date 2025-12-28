#include "systems/collision_system.h"
#include <glm/glm.hpp>
#include <cmath>

void CollisionSystem::update(float delta_time) {
    m_collisions.clear();

    // Get all entities with colliders
    auto entities = m_world->get_entities_with_component<ColliderComponent>();

    // Simple O(n²) collision detection - adequate for small entity counts
    for (size_t i = 0; i < entities.size(); ++i) {
        for (size_t j = i + 1; j < entities.size(); ++j) {
            Entity* entity_a = entities[i];
            Entity* entity_b = entities[j];

            auto* collider_a = entity_a->get_component<ColliderComponent>();
            auto* collider_b = entity_b->get_component<ColliderComponent>();

            if (!collider_a || !collider_b) continue;

            // Skip if either is a trigger (only projectiles are triggers typically)
            if (collider_a->is_trigger || collider_b->is_trigger) {
                // Still detect but don't resolve
                if (check_collision(entity_a, entity_b)) {
                    m_collisions.push_back({entity_a->get_id(), entity_b->get_id()});
                }
                continue;
            }

            // Check collision
            if (check_collision(entity_a, entity_b)) {
                m_collisions.push_back({entity_a->get_id(), entity_b->get_id()});
            }
        }
    }
}

bool CollisionSystem::check_collision(Entity* entity_a, Entity* entity_b) {
    auto* transform_a = entity_a->get_component<TransformComponent>();
    auto* transform_b = entity_b->get_component<TransformComponent>();
    auto* collider_a = entity_a->get_component<ColliderComponent>();
    auto* collider_b = entity_b->get_component<ColliderComponent>();

    if (!transform_a || !transform_b || !collider_a || !collider_b) {
        return false;
    }

    // For now, use circle-circle collision (simplest case)
    if (collider_a->type == ColliderComponent::Type::Circle &&
        collider_b->type == ColliderComponent::Type::Circle) {
        return check_circle_collision(transform_a->position, collider_a->radius,
                                     transform_b->position, collider_b->radius);
    }

    // TODO: Implement other collision types (rectangle, polygon)
    return false;
}

bool CollisionSystem::check_circle_collision(const glm::vec2& pos1, float radius1,
                                            const glm::vec2& pos2, float radius2) {
    float dx = pos2.x - pos1.x;
    float dy = pos2.y - pos1.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    return distance < (radius1 + radius2);
}
