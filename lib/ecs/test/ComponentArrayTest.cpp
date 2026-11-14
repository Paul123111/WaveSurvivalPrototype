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
        ComponentArray<TestComponent> componentArray = ComponentArray<TestComponent>(MAX_ENTITIES);
        EXPECT_EQ(componentArray.sparseSet.getMaxValue(), MAX_ENTITIES);
    }

}