#include <gtest/gtest.h>
#include "LR/Engine.hpp"

using namespace LR;

TEST(ECSTests, MULTIPLE_COMPONENT_WORKS) {
    Engine engine = Engine(Core::API_TYPE::HEADLESS);
    GameObject obj;

    auto& transform = obj.AddComponent<Components::Transform>();
    auto& texture = obj.AddComponent<Components::Texture>();

    auto& transform2 = obj.GetComponent<Components::Transform>();
    auto& texture2 = obj.GetComponent<Components::Texture>();

    EXPECT_EQ(std::addressof(transform), std::addressof(transform2));
    EXPECT_EQ(std::addressof(texture), std::addressof(texture2));
}

//TEST(ECSTests, GET_COMPONENT_RETURNS_NULLPTR_IF_NOT_FOUND) {
//    Engine engine = Engine(Core::API_TYPE::HEADLESS);
//    GameObject obj;
//
//    auto& transform = obj.GetComponent<Components::Transform>();
//    EXPECT_EQ(transform, nullptr);
//}

//TEST(ECSTests, DUPLICATE_ADD_COMPONENT_RETURNS_NULLPTR) {
//    Engine engine = Engine(Core::API_TYPE::HEADLESS);
//    GameObject obj;
//
//    obj.AddComponent<Components::Transform>();
//    Components::Transform& transform = obj.AddComponent<Components::Transform>();
//    EXPECT_EQ(transform, nullptr);
//}

TEST(ECSTests, NORMALIZE_NAME_CONTINUITY) {
    Components::Transform transform;
    std::string name = ComponentRegistry::NormalizeName(typeid(transform).name());

    EXPECT_EQ(name, "Transform");
}

TEST(ECSTests, ECS_ID_BIT_INCREMENTAL_WORKS) {
    ComponentRegistry registry;
    uint64_t id1 = registry.GetComponentID(typeid(Components::Transform).name());
    uint64_t id2 = registry.GetComponentID(typeid(Components::Component).name());

    EXPECT_EQ(id1, 1);
    EXPECT_EQ(id2, 2);
}

TEST(ECSTests, ECS_ID_CACHING_WORKS) {
    ComponentRegistry registry;
    uint64_t id1 = registry.GetComponentID(typeid(Components::Transform).name());
    uint64_t id2 = registry.GetComponentID(typeid(Components::Component).name());

    uint64_t cachedID = registry.GetComponentID(typeid(Components::Transform).name());

    EXPECT_EQ(id1, cachedID);
}

