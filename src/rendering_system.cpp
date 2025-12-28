#include "systems/rendering_system.h"
#include "utils/shape_renderer.h"
#include <glm/glm.hpp>
#include <SDL2/SDL.h>

RenderingSystem::RenderingSystem(SDL_Renderer* renderer, World* world)
    : System(world), m_renderer(renderer), m_camera_position(640.0f, 360.0f), m_camera_zoom(1.0f) {
    m_shape_renderer = std::make_unique<ShapeRenderer>(renderer);
    m_shape_renderer->init_shapes();
}

RenderingSystem::~RenderingSystem() = default;

void RenderingSystem::update(float delta_time) {
    // Clear screen with black background
    SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
    SDL_RenderClear(m_renderer);

    // Update camera position to follow player if exists
    auto players = m_world->get_entities_with_component<PlayerComponent>();
    if (!players.empty()) {
        auto* player_transform = players[0]->get_component<TransformComponent>();
        if (player_transform) {
            m_camera_position = player_transform->position;
        }
    }

    // Get all active entities and render them
    auto entities = m_world->get_active_entities();
    for (auto entity : entities) {
        if (entity->has_component<SpriteComponent>() && entity->has_component<TransformComponent>()) {
            render_entity(entity);
        }
    }

    // Render minimap
    render_minimap();

    // Render HUD (score, lives)
    render_hud();

    // Present the render
    SDL_RenderPresent(m_renderer);
}

void RenderingSystem::render_entity(Entity* entity) {
    auto* transform = entity->get_component<TransformComponent>();
    auto* sprite = entity->get_component<SpriteComponent>();

    if (!transform || !sprite) return;

    // Convert world coordinates to screen coordinates
    glm::vec2 screen_pos = world_to_screen(transform->position);

    // Draw the entity
    m_shape_renderer->draw_shape(sprite->texture_name, screen_pos, transform->rotation,
                                 sprite->scale, sprite->color,
                                 WorldConstants::SCREEN_WIDTH,
                                 WorldConstants::SCREEN_HEIGHT);
}

glm::vec2 RenderingSystem::world_to_screen(const glm::vec2& world_pos) {
    glm::vec2 offset = world_pos - m_camera_position;
    return glm::vec2(WorldConstants::SCREEN_WIDTH / 2.0f, WorldConstants::SCREEN_HEIGHT / 2.0f) + offset * m_camera_zoom;
}

void RenderingSystem::render_minimap() {
    // Minimap in bottom-right corner
    // Minimap dimensions (fixed scale: 1:10)
    int minimap_width = 200;
    int minimap_height = 200;
    int minimap_x = WorldConstants::SCREEN_WIDTH - minimap_width - 10;
    int minimap_y = WorldConstants::SCREEN_HEIGHT - minimap_height - 10;

    SDL_Rect minimap_bounds = {minimap_x, minimap_y, minimap_width, minimap_height};

    // Draw minimap border
    m_shape_renderer->draw_rect(minimap_x, minimap_y, minimap_width, minimap_height,
                               {255, 255, 255, 255}, false);

    // Draw minimap entities
    auto entities = m_world->get_active_entities();
    for (auto entity : entities) {
        if (entity->has_component<TransformComponent>()) {
            render_minimap_entity(entity, minimap_bounds);
        }
    }
}

void RenderingSystem::render_minimap_entity(Entity* entity, SDL_Rect minimap_bounds) {
    auto* transform = entity->get_component<TransformComponent>();
    if (!transform) return;

    // Scale world coordinates to minimap (1:10 scale)
    float scale_x = minimap_bounds.w / WorldConstants::WORLD_WIDTH;
    float scale_y = minimap_bounds.h / WorldConstants::WORLD_HEIGHT;

    int minimap_entity_x = minimap_bounds.x + (int)(transform->position.x * scale_x);
    int minimap_entity_y = minimap_bounds.y + (int)(transform->position.y * scale_y);

    // Color based on entity type
    SDL_Color color = {255, 255, 255, 255}; // Default white
    if (entity->has_component<PlayerComponent>()) {
        color = {0, 255, 0, 255}; // Green for player
    } else if (entity->has_component<AsteroidComponent>()) {
        color = {255, 165, 0, 255}; // Orange for asteroids
    } else if (entity->has_component<EnemyComponent>()) {
        color = {255, 0, 0, 255}; // Red for enemies
    }

    m_shape_renderer->draw_circle(minimap_entity_x, minimap_entity_y, 2, color);
}

void RenderingSystem::render_hud() {
    // This will render score and lives in monospace font
    // TODO: Implement font rendering with SDL_ttf
    // For now, we'll create a placeholder
}
