#include <gtest/gtest.h>
#include "LR/Engine.hpp"

using namespace LR;


TEST(ECSTests, GET_COMPONENT_RETURNS_NULLPTR_IF_NOT_FOUND) {
    Engine engine = Engine(Core::API_TYPE::HEADLESS);
    GameObject obj;

    auto transform = obj.GetComponent<Components::Transform>();
    EXPECT_EQ(transform, nullptr);
}

TEST(ECSTests, DUPLICATE_ADD_COMPONENT_RETURNS_NULLPTR) {
    Engine engine = Engine(Core::API_TYPE::HEADLESS);
    GameObject obj;

    obj.AddComponent<Components::Transform>();
    std::shared_ptr<Components::Transform> transform = obj.AddComponent<Components::Transform>();
    EXPECT_EQ(transform, nullptr);
}

