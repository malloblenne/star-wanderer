#include "game/game_manager.h"
#include "game/entity_factory.h"
#include <random>
#include <cmath>

GameManager::GameManager(World* world)
    : m_world(world), m_current_state(GameState::Menu), m_player(nullptr),
      m_current_wave(0), m_wave_timer(0.0f), m_asteroids_spawned(0),
      m_enemies_spawned(0), m_total_asteroids(0), m_total_enemies(0),
      m_asteroids_destroyed(0), m_enemies_destroyed(0) {}

void GameManager::start_new_game() {
    // Clear existing entities except player
    std::vector<EntityID> to_remove;
    auto entities = m_world->get_active_entities();
    for (auto entity : entities) {
        if (!entity->has_component<PlayerComponent>()) {
            to_remove.push_back(entity->get_id());
        }
    }
    for (auto id : to_remove) {
        m_world->destroy_entity(id);
    }

    m_current_state = GameState::Playing;
    m_current_wave = 1;
    m_wave_timer = 0.0f;
    m_asteroids_spawned = 0;
    m_enemies_spawned = 0;
    m_asteroids_destroyed = 0;
    m_enemies_destroyed = 0;

    // Get wave data and spawn initial asteroids
    WaveData wave = get_wave_data(m_current_wave);
    m_total_asteroids = wave.asteroids_count;
    m_total_enemies = wave.enemies_count;

    spawn_asteroids(wave.asteroids_count);
}

void GameManager::update_wave(float delta_time) {
    if (m_current_state != GameState::Playing) return;

    m_wave_timer += delta_time;

    // Check if wave is complete
    if (is_wave_complete()) {
        m_current_wave++;
        m_wave_timer = 0.0f;
        m_asteroids_spawned = 0;
        m_enemies_spawned = 0;
        m_asteroids_destroyed = 0;
        m_enemies_destroyed = 0;

        WaveData wave = get_wave_data(m_current_wave);
        m_total_asteroids = wave.asteroids_count;
        m_total_enemies = wave.enemies_count;

        spawn_asteroids(wave.asteroids_count);
        spawn_enemies(wave.enemies_count);
    }
}

bool GameManager::is_wave_complete() const {
    return (m_asteroids_destroyed >= m_total_asteroids) &&
           (m_enemies_destroyed >= m_total_enemies);
}

void GameManager::on_entity_destroyed(EntityID id) {
    Entity* entity = m_world->get_entity(id);
    if (!entity) return;

    if (entity->has_component<AsteroidComponent>()) {
        m_asteroids_destroyed++;
        // TODO: Spawn broken pieces
    } else if (entity->has_component<EnemyComponent>()) {
        m_enemies_destroyed++;
    }
}

void GameManager::add_score(int points) {
    if (m_player && m_player->has_component<PlayerComponent>()) {
        auto* player = m_player->get_component<PlayerComponent>();
        player->score += points;
    }
}

void GameManager::remove_life() {
    if (m_player && m_player->has_component<PlayerComponent>()) {
        auto* player = m_player->get_component<PlayerComponent>();
        player->lives--;
        if (player->lives <= 0) {
            m_current_state = GameState::GameOver;
        }
    }
}

bool GameManager::is_game_over() const {
    return m_current_state == GameState::GameOver;
}

int GameManager::get_score() const {
    if (m_player && m_player->has_component<PlayerComponent>()) {
        return m_player->get_component<PlayerComponent>()->score;
    }
    return 0;
}

int GameManager::get_lives() const {
    if (m_player && m_player->has_component<PlayerComponent>()) {
        return m_player->get_component<PlayerComponent>()->lives;
    }
    return 0;
}

WaveData GameManager::get_wave_data(int wave_number) const {
    // Wave progression - increases difficulty
    WaveData data;
    data.wave_number = wave_number;
    data.asteroids_count = 3 + (wave_number - 1) * 2;
    data.enemies_count = std::max(0, wave_number - 2);
    data.spawn_delay = 0.5f;
    return data;
}

void GameManager::spawn_asteroids(int count) {
    EntityFactory factory(m_world);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> pos_dist(0.0f, WorldConstants::WORLD_WIDTH);
    std::uniform_real_distribution<float> vel_dist(-100.0f, 100.0f);

    for (int i = 0; i < count; ++i) {
        glm::vec2 position(pos_dist(gen), pos_dist(gen));
        glm::vec2 velocity(vel_dist(gen), vel_dist(gen));
        factory.create_asteroid(position, velocity, AsteroidComponent::Size::Large);
        m_asteroids_spawned++;
    }
}

void GameManager::spawn_enemies(int count) {
    EntityFactory factory(m_world);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> pos_dist(0.0f, WorldConstants::WORLD_WIDTH);
    std::uniform_real_distribution<float> vel_dist(-50.0f, 50.0f);

    for (int i = 0; i < count; ++i) {
        glm::vec2 position(pos_dist(gen), pos_dist(gen));
        glm::vec2 velocity(vel_dist(gen), vel_dist(gen));
        factory.create_enemy(position, velocity);
        m_enemies_spawned++;
    }
}
