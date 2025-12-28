#include <gtest/gtest.h>
#include "core/ecs.h"
#include "components/components.h"
#include "systems/physics_system.h"

// Test ECS Entity creation and component management
TEST(ECSTest, EntityCreation) {
    World world;
    Entity* entity = world.create_entity();
    
    ASSERT_NE(entity, nullptr);
    EXPECT_EQ(entity->is_active(), true);
}

// Test component addition and retrieval
TEST(ECSTest, ComponentManagement) {
    World world;
    Entity* entity = world.create_entity();
    
    auto* transform = entity->add_component<TransformComponent>(
        glm::vec2(10.0f, 20.0f),
        glm::vec2(1.0f, 2.0f),
        0.5f
    );
    
    EXPECT_NE(transform, nullptr);
    EXPECT_EQ(transform->position.x, 10.0f);
    EXPECT_EQ(transform->position.y, 20.0f);
    
    // Test component retrieval
    auto* retrieved = entity->get_component<TransformComponent>();
    EXPECT_EQ(retrieved, transform);
    
    // Test has_component
    EXPECT_TRUE(entity->has_component<TransformComponent>());
    EXPECT_FALSE(entity->has_component<PhysicsComponent>());
}

// Test Physics System
TEST(PhysicsSystemTest, VelocityIntegration) {
    World world;
    Entity* entity = world.create_entity();
    
    entity->add_component<TransformComponent>(glm::vec2(0.0f), glm::vec2(10.0f, 0.0f), 0.0f);
    entity->add_component<PhysicsComponent>(glm::vec2(0.0f), 1.0f, 0.0f);
    
    PhysicsSystem physics(&world);
    float delta_time = 0.1f;
    
    physics.update(delta_time);
    
    auto* transform = entity->get_component<TransformComponent>();
    EXPECT_NEAR(transform->position.x, 1.0f, 0.001f); // 10 * 0.1 = 1
}

// Test world wrapping
TEST(PhysicsSystemTest, WorldWrapping) {
    World world;
    Entity* entity = world.create_entity();
    
    // Position beyond world boundary
    entity->add_component<TransformComponent>(
        glm::vec2(WorldConstants::WORLD_WIDTH + 100.0f, 0.0f),
        glm::vec2(0.0f),
        0.0f
    );
    entity->add_component<PhysicsComponent>(glm::vec2(0.0f), 1.0f, 0.0f);
    
    PhysicsSystem physics(&world);
    physics.update(0.016f);
    
    auto* transform = entity->get_component<TransformComponent>();
    EXPECT_LT(transform->position.x, WorldConstants::WORLD_WIDTH);
    EXPECT_GE(transform->position.x, 0.0f);
}

// Test Health component
TEST(HealthComponentTest, Damage) {
    auto health = std::make_unique<HealthComponent>(100.0f);
    
    EXPECT_EQ(health->health, 100.0f);
    EXPECT_TRUE(health->is_alive);
    
    health->take_damage(30.0f);
    EXPECT_EQ(health->health, 70.0f);
    EXPECT_TRUE(health->is_alive);
    
    health->take_damage(100.0f);
    EXPECT_EQ(health->health, 0.0f);
    EXPECT_FALSE(health->is_alive);
}

// Test Health healing
TEST(HealthComponentTest, Healing) {
    auto health = std::make_unique<HealthComponent>(100.0f);
    health->take_damage(50.0f);
    
    EXPECT_EQ(health->health, 50.0f);
    
    health->heal(30.0f);
    EXPECT_EQ(health->health, 80.0f);
    
    health->heal(50.0f);
    EXPECT_EQ(health->health, 100.0f); // Capped at max
}

// Test Weapon system
TEST(WeaponComponentTest, FireRateLimiting) {
    auto weapon = std::make_unique<WeaponComponent>(5.0f); // 5 shots/sec
    
    EXPECT_TRUE(weapon->can_fire());
    
    weapon->fire();
    EXPECT_FALSE(weapon->can_fire());
    
    weapon->update(0.3f); // Wait 300ms
    EXPECT_TRUE(weapon->can_fire()); // 1/5 = 200ms per shot
}

// Test World entity queries
TEST(WorldTest, EntityQueries) {
    World world;
    
    // Create entities with different components
    Entity* entity1 = world.create_entity();
    entity1->add_component<TransformComponent>();
    entity1->add_component<PhysicsComponent>();
    
    Entity* entity2 = world.create_entity();
    entity2->add_component<TransformComponent>();
    entity2->add_component<SpriteComponent>();
    
    Entity* entity3 = world.create_entity();
    entity3->add_component<PhysicsComponent>();
    
    // Test single component query
    auto with_transform = world.get_entities_with_component<TransformComponent>();
    EXPECT_EQ(with_transform.size(), 2);
    
    auto with_physics = world.get_entities_with_component<PhysicsComponent>();
    EXPECT_EQ(with_physics.size(), 2);
    
    // Test multi-component query
    auto with_both = world.get_entities_with_components<TransformComponent, PhysicsComponent>();
    EXPECT_EQ(with_both.size(), 1);
    EXPECT_EQ(with_both[0]->get_id(), entity1->get_id());
}

// Test entity deactivation
TEST(WorldTest, EntityDeactivation) {
    World world;
    
    Entity* entity1 = world.create_entity();
    Entity* entity2 = world.create_entity();
    
    entity1->add_component<TransformComponent>();
    entity2->add_component<TransformComponent>();
    
    auto active = world.get_active_entities();
    EXPECT_EQ(active.size(), 2);
    
    entity1->set_active(false);
    
    active = world.get_active_entities();
    EXPECT_EQ(active.size(), 1);
}
