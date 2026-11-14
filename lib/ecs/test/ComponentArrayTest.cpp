#include <gtest/gtest.h>
#include <ecs.h>

namespace
{
    struct TestComponent
    {
        int testValue = 0;
    };

    TEST(ComponentArrayTest, ConstructorTest) {
        constexpr int MAX_ENTITIES = 10;
        auto componentArray = ComponentArray<TestComponent>(MAX_ENTITIES);
        EXPECT_EQ(componentArray.sparseSet.getMaxValue(), MAX_ENTITIES);
    }

    TEST(ComponentArrayTest, AddComponentTest) {
        auto component1 = TestComponent({1});
        auto component2 = TestComponent({2});
        auto component3 = TestComponent({2});

        constexpr int MAX_ENTITIES = 10;
        auto componentArray = ComponentArray<TestComponent>(MAX_ENTITIES);

        // test add when valid
        componentArray.addComponent(0, component1);
        componentArray.addComponent(MAX_ENTITIES, component2);
        EXPECT_EQ(componentArray.getComponent(0).testValue, component1.testValue);
        EXPECT_EQ(componentArray.getComponent(MAX_ENTITIES).testValue, component2.testValue);

        // test add when invalid
        componentArray.addComponent(-1, component3);
        componentArray.addComponent(MAX_ENTITIES+1, component3);
        EXPECT_EQ(componentArray.getComponentsVector().size(), 2);

    }

}