#pragma once

#include "core/ecs.h"
#include "components/components.h"
#include <memory>

// Forward declare World since we need it for entity queries
class InputSystem : public System {
public:
    explicit InputSystem(World* world) : System(world) {}
    void update(float delta_time) override;

private:
    void handle_player_input(Entity* player);
};
