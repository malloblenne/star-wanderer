#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include <unordered_map>
#include <typeinfo>
#include <functional>

// Type alias for entity ID
using EntityID = uint32_t;

// Forward declarations
class World;

// Component base class
class Component {
public:
    virtual ~Component() = default;
    virtual const std::type_info& get_type() const = 0;
};

// Typed component wrapper for RTTI
template<typename T>
class TypedComponent : public Component {
public:
    const std::type_info& get_type() const override {
        return typeid(T);
    }
};

// Entity class manages components
class Entity {
public:
    explicit Entity(EntityID id) : m_id(id), m_active(true) {}

    EntityID get_id() const { return m_id; }
    bool is_active() const { return m_active; }
    void set_active(bool active) { m_active = active; }

    // Add a component to this entity
    template<typename T, typename... Args>
    T* add_component(Args&&... args) {
        auto component = std::make_unique<T>(std::forward<Args>(args)...);
        T* ptr = component.get();
        m_components[&typeid(T)] = std::move(component);
        return ptr;
    }

    // Get a component by type
    template<typename T>
    T* get_component() const {
        auto it = m_components.find(&typeid(T));
        if (it != m_components.end()) {
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }

    // Check if entity has a component
    template<typename T>
    bool has_component() const {
        return m_components.find(&typeid(T)) != m_components.end();
    }

    // Remove a component by type
    template<typename T>
    void remove_component() {
        m_components.erase(&typeid(T));
    }

private:
    EntityID m_id;
    bool m_active;
    std::unordered_map<const std::type_info*, std::unique_ptr<Component>> m_components;
};

// System base class
class System {
public:
    explicit System(World* world);
    virtual ~System() = default;
    virtual void update(float delta_time) = 0;

protected:
    World* m_world;
};

// World/Registry that manages entities and systems
class World {
public:
    World() : m_next_entity_id(1) {}

    // Entity management
    Entity* create_entity() {
        EntityID id = m_next_entity_id++;
        auto entity = std::make_unique<Entity>(id);
        Entity* ptr = entity.get();
        m_entities[id] = std::move(entity);
        return ptr;
    }

    Entity* get_entity(EntityID id) const {
        auto it = m_entities.find(id);
        if (it != m_entities.end()) {
            return it->second.get();
        }
        return nullptr;
    }

    void destroy_entity(EntityID id) {
        m_entities.erase(id);
    }

    // Get all active entities
    std::vector<Entity*> get_active_entities() const {
        std::vector<Entity*> active;
        for (const auto& [id, entity] : m_entities) {
            if (entity->is_active()) {
                active.push_back(entity.get());
            }
        }
        return active;
    }

    // Get entities with specific component types
    template<typename T>
    std::vector<Entity*> get_entities_with_component() const {
        std::vector<Entity*> result;
        for (const auto& [id, entity] : m_entities) {
            if (entity->is_active() && entity->template has_component<T>()) {
                result.push_back(entity.get());
            }
        }
        return result;
    }

    // Variadic template for getting entities with multiple components
    template<typename T, typename U, typename... Rest>
    std::vector<Entity*> get_entities_with_components() const {
        std::vector<Entity*> result;
        for (const auto& [id, entity] : m_entities) {
            if (entity->is_active() && 
                entity->template has_component<T>() && 
                entity->template has_component<U>()) {
                if constexpr (sizeof...(Rest) > 0) {
                    // Check remaining components
                    if (check_components<Rest...>(entity.get())) {
                        result.push_back(entity.get());
                    }
                } else {
                    result.push_back(entity.get());
                }
            }
        }
        return result;
    }

    // System management
    void add_system(std::unique_ptr<System> system) {
        m_systems.push_back(std::move(system));
    }

    void update(float delta_time) {
        for (auto& system : m_systems) {
            system->update(delta_time);
        }
    }

    EntityID get_entity_count() const { return m_entities.size(); }

private:
    template<typename T, typename... Rest>
    static bool check_components(Entity* entity) {
        if (!entity->has_component<T>()) return false;
        if constexpr (sizeof...(Rest) > 0) {
            return check_components<Rest...>(entity);
        }
        return true;
    }

    std::unordered_map<EntityID, std::unique_ptr<Entity>> m_entities;
    std::vector<std::unique_ptr<System>> m_systems;
    EntityID m_next_entity_id;
};

// Inline implementation of System constructor (after World is defined)
inline System::System(World* world) : m_world(world) {}
