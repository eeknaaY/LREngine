#include <gtest/gtest.h>
#define private public
#define protected public

#include "LR/Engine.hpp"

#undef private
#undef protected

using namespace LR;



TEST(ECSTests, MULTIPLE_COMPONENT_WORKS) {
    Engine engine = Engine(Core::API_TYPE::HEADLESS);
    GameObject obj;

    auto transform = obj.AddComponent<Components::Transform>();
    //auto texture = obj.AddComponent<Components::Texture>();

    auto transform2 = obj.GetComponent<Components::Transform>();
    //auto texture2 = obj.GetComponent<Components::Texture>();

    transform.operator->();
    //texture.operator->();

    EXPECT_EQ(transform.m_CachedPointer, transform2.m_CachedPointer);
    //EXPECT_EQ(texture.m_CachedPointer, texture2.m_CachedPointer);
}

//TEST(ECSTests, GET_COMPONENT_RETURNS_NULLPTR_IF_NOT_FOUND) {
//    Engine engine = Engine(Core::API_TYPE::HEADLESS);
//    GameObject obj;
//
//    auto transform = obj.GetComponent<Components::Transform>();
//    EXPECT_EQ(transform.GetPtr(), nullptr);
//}
//
//TEST(ECSTests, DUPLICATE_ADD_COMPONENT_RETURNS_NULLPTR) {
//    Engine engine = Engine(Core::API_TYPE::HEADLESS);
//    GameObject obj;
//
//    obj.AddComponent<Components::Transform>();
//    ComponentPointer<Components::Transform> transform = obj.AddComponent<Components::Transform>();
//    EXPECT_EQ(transform.GetPtr(), nullptr);
//}
//
//TEST(ECSTests, NORMALIZE_NAME_CONTINUITY) {
//    Components::Transform transform;
//    std::string name = ComponentRegistry::NormalizeName(typeid(transform).name());
//
//    EXPECT_EQ(name, "Transform");
//}
//
//TEST(ECSTests, ECS_ID_BIT_INCREMENTAL_WORKS) {
//    ComponentRegistry registry;
//    uint64_t id1 = registry.GetComponentID(typeid(Components::Transform).name());
//    uint64_t id2 = registry.GetComponentID(typeid(Components::Component).name());
//
//    EXPECT_EQ(id1, 1);
//    EXPECT_EQ(id2, 2);
//}
//
//TEST(ECSTests, ECS_ID_CACHING_WORKS) {
//    ComponentRegistry registry;
//    uint64_t id1 = registry.GetComponentID(typeid(Components::Transform).name());
//    uint64_t id2 = registry.GetComponentID(typeid(Components::Component).name());
//
//    uint64_t cachedID = registry.GetComponentID(typeid(Components::Transform).name());
//
//    EXPECT_EQ(id1, cachedID);
//    EXPECT_EQ(true, true);
//}

