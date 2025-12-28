#include "utils/shape_renderer.h"
#include <cmath>
#include <algorithm>

ShapeRenderer::ShapeRenderer(SDL_Renderer* renderer) : m_renderer(renderer) {}

ShapeRenderer::~ShapeRenderer() {
    for (auto& [name, texture] : m_shape_textures) {
        if (texture) SDL_DestroyTexture(texture);
    }
}

void ShapeRenderer::init_shapes() {
    // Prerender common shapes
    m_shape_textures["player"] = create_player_ship_texture(32);
    m_shape_textures["asteroid_large"] = create_asteroid_texture(48, "large");
    m_shape_textures["asteroid_medium"] = create_asteroid_texture(32, "medium");
    m_shape_textures["asteroid_small"] = create_asteroid_texture(16, "small");
    m_shape_textures["enemy"] = create_enemy_ship_texture(32);
    m_shape_textures["projectile"] = create_projectile_texture(8);
    m_shape_textures["circle"] = create_circle_texture(16);
    m_shape_textures["triangle"] = create_triangle_texture(32);
}

void ShapeRenderer::draw_shape(const std::string& shape_name,
                              const glm::vec2& position,
                              float rotation,
                              float scale,
                              const glm::vec4& color,
                              int screen_width,
                              int screen_height) {
    auto it = m_shape_textures.find(shape_name);
    if (it == m_shape_textures.end()) {
        return; // Shape not found
    }

    SDL_Texture* texture = it->second;
    
    int w, h;
    SDL_QueryTexture(texture, nullptr, nullptr, &w, &h);

    SDL_Rect dest;
    dest.w = (int)(w * scale);
    dest.h = (int)(h * scale);
    dest.x = (int)(position.x - dest.w / 2);
    dest.y = (int)(position.y - dest.h / 2);

    // Clamp to screen for now (or we could implement wrapping)
    if (dest.x + dest.w < 0 || dest.x > screen_width ||
        dest.y + dest.h < 0 || dest.y > screen_height) {
        return; // Off-screen
    }

    // Set color modulation
    SDL_SetTextureColorMod(texture, 
                          (Uint8)(color.r * 255),
                          (Uint8)(color.g * 255),
                          (Uint8)(color.b * 255));
    SDL_SetTextureAlphaMod(texture, (Uint8)(color.a * 255));

    // Render with rotation
    SDL_RenderCopyEx(m_renderer, texture, nullptr, &dest,
                    rotation * 180.0f / 3.14159265f, nullptr, SDL_FLIP_NONE);
}

void ShapeRenderer::draw_circle(int x, int y, int radius, const SDL_Color& color) {
    // Draw filled circle using Bresenham's algorithm
    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    
    int cx = x;
    int cy = y;
    int r2 = radius * radius;
    
    for (int px = -radius; px <= radius; ++px) {
        int dx2 = px * px;
        int dy = (int)std::sqrt(r2 - dx2);
        SDL_RenderDrawLineF(m_renderer, cx + px, cy - dy, cx + px, cy + dy);
    }
}

void ShapeRenderer::draw_line(int x1, int y1, int x2, int y2, const SDL_Color& color) {
    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDrawLine(m_renderer, x1, y1, x2, y2);
}

void ShapeRenderer::draw_rect(int x, int y, int w, int h, const SDL_Color& color, bool filled) {
    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, w, h};
    
    if (filled) {
        SDL_RenderFillRect(m_renderer, &rect);
    } else {
        SDL_RenderDrawRect(m_renderer, &rect);
    }
}

void ShapeRenderer::draw_triangle(const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3,
                                 const SDL_Color& color, bool filled) {
    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    
    int x1 = (int)p1.x, y1 = (int)p1.y;
    int x2 = (int)p2.x, y2 = (int)p2.y;
    int x3 = (int)p3.x, y3 = (int)p3.y;

    // Draw edges
    SDL_RenderDrawLine(m_renderer, x1, y1, x2, y2);
    SDL_RenderDrawLine(m_renderer, x2, y2, x3, y3);
    SDL_RenderDrawLine(m_renderer, x3, y3, x1, y1);
    
    // TODO: Implement filled triangle if needed
}

// Texture creation functions
SDL_Texture* ShapeRenderer::create_player_ship_texture(int size) {
    // Create a surface for the player ship (triangle pointing up)
    SDL_Surface* surface = SDL_CreateRGBSurface(0, size, size, 32,
                                               0xFF000000, 0x00FF0000,
                                               0x0000FF00, 0x000000FF);
    
    // Fill with transparent
    SDL_FillRect(surface, nullptr, 0x00000000);

    uint32_t white = SDL_MapRGB(surface->format, 255, 255, 255);
    
    // Draw triangle (player ship pointing right)
    // Top point
    int x_center = size / 2;
    int y_center = size / 2;
    
    draw_line_on_surface(surface, x_center + size/4, y_center - size/4, x_center - size/4, y_center, white);
    draw_line_on_surface(surface, x_center - size/4, y_center, x_center + size/4, y_center + size/4, white);
    draw_line_on_surface(surface, x_center + size/4, y_center + size/4, x_center + size/4, y_center - size/4, white);

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

SDL_Texture* ShapeRenderer::create_asteroid_texture(int size, const std::string& variant) {
    SDL_Surface* surface = SDL_CreateRGBSurface(0, size, size, 32,
                                               0xFF000000, 0x00FF0000,
                                               0x0000FF00, 0x000000FF);
    
    SDL_FillRect(surface, nullptr, 0x00000000);

    uint32_t orange = SDL_MapRGB(surface->format, 255, 165, 0);
    
    // Draw irregular polygon for asteroid
    int center_x = size / 2;
    int center_y = size / 2;
    int radius = size / 2 - 2;

    // Simple irregular hexagon
    for (int i = 0; i < 6; ++i) {
        float angle1 = i * 3.14159265f / 3.0f;
        float angle2 = (i + 1) * 3.14159265f / 3.0f;
        
        int x1 = center_x + (int)(radius * std::cos(angle1));
        int y1 = center_y + (int)(radius * std::sin(angle1));
        int x2 = center_x + (int)(radius * std::cos(angle2));
        int y2 = center_y + (int)(radius * std::sin(angle2));

        draw_line_on_surface(surface, x1, y1, x2, y2, orange);
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

SDL_Texture* ShapeRenderer::create_enemy_ship_texture(int size) {
    SDL_Surface* surface = SDL_CreateRGBSurface(0, size, size, 32,
                                               0xFF000000, 0x00FF0000,
                                               0x0000FF00, 0x000000FF);
    
    SDL_FillRect(surface, nullptr, 0x00000000);

    uint32_t red = SDL_MapRGB(surface->format, 255, 0, 0);
    
    // Draw triangle (enemy ship)
    int cx = size / 2;
    int cy = size / 2;
    int half = size / 3;

    draw_line_on_surface(surface, cx + half, cy - half, cx - half, cy, red);
    draw_line_on_surface(surface, cx - half, cy, cx + half, cy + half, red);
    draw_line_on_surface(surface, cx + half, cy + half, cx + half, cy - half, red);

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

SDL_Texture* ShapeRenderer::create_projectile_texture(int size) {
    SDL_Surface* surface = SDL_CreateRGBSurface(0, size, size, 32,
                                               0xFF000000, 0x00FF0000,
                                               0x0000FF00, 0x000000FF);
    
    SDL_FillRect(surface, nullptr, 0x00000000);

    uint32_t cyan = SDL_MapRGB(surface->format, 0, 255, 255);
    
    // Draw small circle
    int center = size / 2;
    draw_line_on_surface(surface, center - 1, center - 1, center + 1, center - 1, cyan);
    draw_line_on_surface(surface, center + 1, center - 1, center + 1, center + 1, cyan);
    draw_line_on_surface(surface, center + 1, center + 1, center - 1, center + 1, cyan);
    draw_line_on_surface(surface, center - 1, center + 1, center - 1, center - 1, cyan);

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

SDL_Texture* ShapeRenderer::create_circle_texture(int radius) {
    int size = radius * 2;
    SDL_Surface* surface = SDL_CreateRGBSurface(0, size, size, 32,
                                               0xFF000000, 0x00FF0000,
                                               0x0000FF00, 0x000000FF);
    
    SDL_FillRect(surface, nullptr, 0x00000000);

    uint32_t white = SDL_MapRGB(surface->format, 255, 255, 255);
    
    // Draw circle using Bresenham's algorithm
    int x = radius - 1;
    int y = 0;
    int dx = 1;
    int dy = 1;
    int err = dx - (radius * 2);

    while (x >= y) {
        draw_line_on_surface(surface, radius + x, radius + y, radius + x, radius + y, white);
        draw_line_on_surface(surface, radius - x, radius + y, radius - x, radius + y, white);
        draw_line_on_surface(surface, radius + y, radius + x, radius + y, radius + x, white);
        draw_line_on_surface(surface, radius - y, radius + x, radius - y, radius + x, white);

        if (err <= 0) {
            y++;
            err += dy;
            dy += 2;
        } else {
            x--;
            dx += 2;
            err += dx - (radius * 2);
        }
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

SDL_Texture* ShapeRenderer::create_triangle_texture(int size) {
    SDL_Surface* surface = SDL_CreateRGBSurface(0, size, size, 32,
                                               0xFF000000, 0x00FF0000,
                                               0x0000FF00, 0x000000FF);
    
    SDL_FillRect(surface, nullptr, 0x00000000);

    uint32_t white = SDL_MapRGB(surface->format, 255, 255, 255);
    
    int cx = size / 2;
    int h = size / 2;

    draw_line_on_surface(surface, cx, 0, 0, h * 2, white);
    draw_line_on_surface(surface, 0, h * 2, size, h * 2, white);
    draw_line_on_surface(surface, size, h * 2, cx, 0, white);

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

void ShapeRenderer::draw_line_on_surface(SDL_Surface* surface, int x0, int y0, int x1, int y1, uint32_t color) {
    // Bresenham's line algorithm
    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        if (x0 >= 0 && x0 < surface->w && y0 >= 0 && y0 < surface->h) {
            uint32_t* pixels = (uint32_t*)surface->pixels;
            pixels[y0 * surface->w + x0] = color;
        }

        if (x0 == x1 && y0 == y1) break;

        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}
