#pragma once

#include "core/ecs.h"
#include "components/components.h"
#include <glm/glm.hpp>
#include <vector>

struct CollisionEvent {
    EntityID entity_a;
    EntityID entity_b;
};

// Collision System - detects and resolves collisions
class CollisionSystem : public System {
public:
    explicit CollisionSystem(World* world) : System(world) {}
    void update(float delta_time) override;
    
    const std::vector<CollisionEvent>& get_collisions() const { return m_collisions; }
    void clear_collisions() { m_collisions.clear(); }

private:
    std::vector<CollisionEvent> m_collisions;

    bool check_collision(Entity* entity_a, Entity* entity_b);
    bool check_circle_collision(const glm::vec2& pos1, float radius1,
                               const glm::vec2& pos2, float radius2);
};
