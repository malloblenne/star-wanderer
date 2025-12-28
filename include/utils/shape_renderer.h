#pragma once

#include <SDL2/SDL.h>
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>
#include <memory>

// Handles rendering of prerendered shapes
class ShapeRenderer {
public:
    explicit ShapeRenderer(SDL_Renderer* renderer);
    ~ShapeRenderer();

    // Prerender and cache shapes on startup
    void init_shapes();

    // Draw a cached shape
    void draw_shape(const std::string& shape_name, 
                   const glm::vec2& position, 
                   float rotation,
                   float scale,
                   const glm::vec4& color,
                   int screen_width,
                   int screen_height);

    // Draw raw geometric primitives (for UI, minimap, etc.)
    void draw_circle(int x, int y, int radius, const SDL_Color& color);
    void draw_line(int x1, int y1, int x2, int y2, const SDL_Color& color);
    void draw_rect(int x, int y, int w, int h, const SDL_Color& color, bool filled = false);
    void draw_triangle(const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3, 
                      const SDL_Color& color, bool filled = false);

private:
    SDL_Renderer* m_renderer;
    std::unordered_map<std::string, SDL_Texture*> m_shape_textures;

    // Helper functions to create shape textures
    SDL_Texture* create_player_ship_texture(int size);
    SDL_Texture* create_asteroid_texture(int size, const std::string& variant);
    SDL_Texture* create_enemy_ship_texture(int size);
    SDL_Texture* create_projectile_texture(int size);
    SDL_Texture* create_circle_texture(int radius);
    SDL_Texture* create_triangle_texture(int size);

    // Bresenham line drawing (for primitive shapes on surface)
    void draw_line_on_surface(SDL_Surface* surface, int x0, int y0, int x1, int y1, uint32_t color);
};
