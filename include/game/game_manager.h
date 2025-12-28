#pragma once

#include "core/ecs.h"
#include "components/components.h"
#include <vector>

// Game state enumeration
enum class GameState {
    Menu,
    Playing,
    Paused,
    GameOver
};

// Wave data structure
struct WaveData {
    int wave_number;
    int asteroids_count;
    int enemies_count;
    float spawn_delay;
};

// Game manager - handles game logic, state, and wave progression
class GameManager {
public:
    explicit GameManager(World* world);

    // State management
    GameState get_state() const { return m_current_state; }
    void set_state(GameState state) { m_current_state = state; }

    // Player management
    Entity* get_player() const { return m_player; }
    void set_player(Entity* player) { m_player = player; }

    // Wave management
    void start_new_game();
    void update_wave(float delta_time);
    int get_current_wave() const { return m_current_wave; }
    bool is_wave_complete() const;
    void on_entity_destroyed(EntityID id);

    // Score and lives
    void add_score(int points);
    void remove_life();
    bool is_game_over() const;

    // Getters
    int get_score() const;
    int get_lives() const;

private:
    World* m_world;
    GameState m_current_state;
    Entity* m_player;
    int m_current_wave;
    float m_wave_timer;
    int m_asteroids_spawned;
    int m_enemies_spawned;
    int m_total_asteroids;
    int m_total_enemies;
    int m_asteroids_destroyed;
    int m_enemies_destroyed;

    WaveData get_wave_data(int wave_number) const;
    void spawn_asteroids(int count);
    void spawn_enemies(int count);
};
