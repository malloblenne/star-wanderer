#pragma once

#include "core/ecs.h"
#include <glm/glm.hpp>
#include <string>
#include <cmath>

// Transform component - Position and velocity in world space
class TransformComponent : public TypedComponent<TransformComponent> {
public:
    glm::vec2 position;
    glm::vec2 velocity;
    float rotation; // in radians

    TransformComponent(glm::vec2 pos = glm::vec2(0.0f), 
                       glm::vec2 vel = glm::vec2(0.0f),
                       float rot = 0.0f)
        : position(pos), velocity(vel), rotation(rot) {}
};

// PhysicsComponent - Handles physics properties like mass and acceleration
class PhysicsComponent : public TypedComponent<PhysicsComponent> {
public:
    glm::vec2 acceleration;
    float mass;
    float drag; // friction/air resistance (0.0 to 1.0)

    PhysicsComponent(glm::vec2 acc = glm::vec2(0.0f), 
                     float m = 1.0f,
                     float d = 0.0f)
        : acceleration(acc), mass(m), drag(d) {}
};

// SpriteComponent - For rendering
class SpriteComponent : public TypedComponent<SpriteComponent> {
public:
    std::string texture_name; // reference to prerendered texture
    glm::vec4 color; // RGBA color for tint
    float scale;
    int layer; // for rendering order

    SpriteComponent(const std::string& name = "default",
                    glm::vec4 col = glm::vec4(1.0f),
                    float s = 1.0f,
                    int l = 0)
        : texture_name(name), color(col), scale(s), layer(l) {}
};

// ColliderComponent - For collision detection
class ColliderComponent : public TypedComponent<ColliderComponent> {
public:
    enum class Type {
        Circle,
        Rectangle,
        Polygon
    };

    Type type;
    float radius; // for circle colliders
    glm::vec2 size; // for rectangle colliders (width, height)
    float* polygon_points; // for polygon colliders
    int polygon_point_count;
    bool is_trigger; // if true, doesn't resolve collisions

    ColliderComponent(Type t = Type::Circle, float r = 1.0f, bool trigger = false)
        : type(t), radius(r), size(0.0f), polygon_points(nullptr), 
          polygon_point_count(0), is_trigger(trigger) {}

    ~ColliderComponent() {
        delete[] polygon_points;
    }
};

// HealthComponent - For objects that can be damaged
class HealthComponent : public TypedComponent<HealthComponent> {
public:
    float health;
    float max_health;
    bool is_alive;

    HealthComponent(float max_hp = 100.0f)
        : health(max_hp), max_health(max_hp), is_alive(true) {}

    void take_damage(float damage) {
        health -= damage;
        if (health <= 0.0f) {
            health = 0.0f;
            is_alive = false;
        }
    }

    void heal(float amount) {
        health = std::min(health + amount, max_health);
    }
};

// WeaponComponent - For entities that can shoot
class WeaponComponent : public TypedComponent<WeaponComponent> {
public:
    float fire_rate; // bullets per second
    float fire_timer; // time until next shot available
    float projectile_speed;
    float projectile_damage;

    WeaponComponent(float rate = 5.0f, 
                    float speed = 300.0f,
                    float damage = 10.0f)
        : fire_rate(rate), fire_timer(0.0f), 
          projectile_speed(speed), projectile_damage(damage) {}

    bool can_fire() const { return fire_timer <= 0.0f; }
    void fire() { fire_timer = 1.0f / fire_rate; }
    void update(float delta_time) {
        fire_timer -= delta_time;
    }
};

// AsteroidComponent - Specific data for asteroids
class AsteroidComponent : public TypedComponent<AsteroidComponent> {
public:
    enum class Size {
        Large,
        Medium,
        Small
    };

    Size size;
    int break_count; // how many pieces when destroyed

    AsteroidComponent(Size s = Size::Large, int breaks = 2)
        : size(s), break_count(breaks) {}
};

// EnemyComponent - For enemy spaceships
class EnemyComponent : public TypedComponent<EnemyComponent> {
public:
    enum class State {
        Idle,
        Hunting,
        Attacking
    };

    State state;
    float detection_range;
    EntityID target_id; // ID of target entity
    float attack_cooldown;

    EnemyComponent(float range = 300.0f)
        : state(State::Idle), detection_range(range), 
          target_id(0), attack_cooldown(0.0f) {}
};

// ProjectileComponent - For bullets/projectiles
class ProjectileComponent : public TypedComponent<ProjectileComponent> {
public:
    EntityID owner_id; // who fired this projectile
    float damage;
    float lifetime; // seconds until it expires
    float max_lifetime;

    ProjectileComponent(EntityID owner = 0, float dmg = 10.0f, float life = 5.0f)
        : owner_id(owner), damage(dmg), lifetime(life), max_lifetime(life) {}
};

// PlayerComponent - Marks this entity as the player
class PlayerComponent : public TypedComponent<PlayerComponent> {
public:
    int score;
    int lives;
    float invulnerability_timer; // frames of invulnerability after hit

    PlayerComponent(int initial_lives = 3)
        : score(0), lives(initial_lives), invulnerability_timer(0.0f) {}
};

// Constant definitions for world
struct WorldConstants {
    static constexpr float WORLD_WIDTH = 3840.0f;   // 3 screens × 1280
    static constexpr float WORLD_HEIGHT = 2160.0f;  // 3 screens × 720
    static constexpr float SCREEN_WIDTH = 1280.0f;
    static constexpr float SCREEN_HEIGHT = 720.0f;
};
