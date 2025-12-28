#pragma once

#include "core/ecs.h"
#include "components/components.h"
#include <SDL2/SDL.h>
#include <memory>

// Forward declaration
class ShapeRenderer;

// Rendering System - draws entities to screen
class RenderingSystem : public System {
public:
    explicit RenderingSystem(SDL_Renderer* renderer, World* world);
    ~RenderingSystem();

    void update(float delta_time) override;
    void set_camera_position(glm::vec2 pos) { m_camera_position = pos; }
    void set_camera_zoom(float zoom) { m_camera_zoom = zoom; }

    // Minimap functions
    void render_minimap();

private:
    SDL_Renderer* m_renderer;
    std::unique_ptr<ShapeRenderer> m_shape_renderer;
    glm::vec2 m_camera_position;
    float m_camera_zoom;

    void render_entity(Entity* entity);
    void render_minimap_entity(Entity* entity, SDL_Rect minimap_bounds);
    void render_hud();
    glm::vec2 world_to_screen(const glm::vec2& world_pos);
};
