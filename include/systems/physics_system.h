#pragma once

#include "core/ecs.h"
#include "components/components.h"
#include <glm/glm.hpp>

// Physics System - updates position and velocity based on forces
class PhysicsSystem : public System {
public:
    explicit PhysicsSystem(World* world) : System(world) {}
    void update(float delta_time) override;

private:
    // Apply wrapping to world boundaries
    void apply_world_wrapping(glm::vec2& position);
};
