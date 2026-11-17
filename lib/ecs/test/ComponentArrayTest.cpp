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
        auto componentArray = ComponentVector<TestComponent>(MAX_ENTITIES);
        EXPECT_EQ(componentArray.sparseSet.getMaxValue(), MAX_ENTITIES);
    }

    TEST(ComponentArrayTest, AddComponentTest) {
        auto component1 = TestComponent({1});
        auto component2 = TestComponent({2});
        auto component3 = TestComponent({2});

        constexpr int MAX_ENTITIES = 10;
        auto componentArray = ComponentVector<TestComponent>(MAX_ENTITIES);

        // valid
        componentArray.addComponent(0, component1);
        componentArray.addComponent(MAX_ENTITIES, component2);
        EXPECT_EQ(componentArray.getComponent(0).testValue, component1.testValue);
        EXPECT_EQ(componentArray.getComponent(MAX_ENTITIES).testValue, component2.testValue);

        // invalid
        componentArray.addComponent(-1, component3);
        componentArray.addComponent(MAX_ENTITIES+1, component3);
        EXPECT_EQ(componentArray.getComponentsVector().size(), 2);

        // already exists
        componentArray.addComponent(0, component3);
        EXPECT_EQ(componentArray.getComponent(0).testValue, component1.testValue);
        EXPECT_EQ(componentArray.getComponentsVector().size(), 2);

        // duplicate component
        componentArray.addComponent(5, component2);
        EXPECT_EQ(componentArray.getComponent(5).testValue, component2.testValue);
        EXPECT_EQ(componentArray.getComponent(MAX_ENTITIES).testValue, component2.testValue);
    }

    TEST(ComponentArrayTest, GetComponentTest) {
        auto component1 = TestComponent({1});
        auto component2 = TestComponent({2});
        auto component3 = TestComponent({2});

        constexpr int MAX_ENTITIES = 10;
        auto componentArray = ComponentVector<TestComponent>(MAX_ENTITIES);
        componentArray.addComponent(0, component1);
        componentArray.addComponent(MAX_ENTITIES, component2);
        componentArray.addComponent(5, component2);
        componentArray.addComponent(1, component3);

        // valid searches
        EXPECT_EQ(componentArray.getComponent(0).testValue, component1.testValue);
        EXPECT_EQ(componentArray.getComponent(MAX_ENTITIES).testValue, component2.testValue);
        EXPECT_EQ(componentArray.getComponent(5).testValue, component2.testValue);
        EXPECT_EQ(componentArray.getComponent(1).testValue, component3.testValue);

        // try changing duplicate component - just making sure that the value of one is not dependent on the other
        componentArray.getComponent(MAX_ENTITIES).testValue = -1;
        EXPECT_EQ(componentArray.getComponent(MAX_ENTITIES).testValue, -1);
        EXPECT_EQ(componentArray.getComponent(5).testValue, 2);

        // overwrite component - does not currently do anything
        componentArray.addComponent(0, component2);
        EXPECT_EQ(componentArray.getComponent(0).testValue, component1.testValue);
    }

    TEST(ComponentArrayTest, ContainsTest) {
        auto component1 = TestComponent({1});
        auto component2 = TestComponent({2});
        auto component3 = TestComponent({2});

        constexpr int MAX_ENTITIES = 5;
        auto componentArray = ComponentVector<TestComponent>(MAX_ENTITIES);

        EXPECT_FALSE(componentArray.contains(0));
        EXPECT_FALSE(componentArray.contains(MAX_ENTITIES));
        componentArray.addComponent(0, component1);
        componentArray.addComponent(MAX_ENTITIES, component2);
        EXPECT_TRUE(componentArray.contains(0));
        EXPECT_TRUE(componentArray.contains(MAX_ENTITIES));

        EXPECT_FALSE(componentArray.contains(MAX_ENTITIES+1));
        EXPECT_FALSE(componentArray.contains(-1));
    }

    TEST(ComponentArrayTest, DeleteComponentTest) {
        auto component1 = TestComponent({1});
        auto component2 = TestComponent({2});
        auto component3 = TestComponent({2});

        constexpr int MAX_ENTITIES = 10;
        auto componentArray = ComponentVector<TestComponent>(MAX_ENTITIES);

        // check delete in empty array does not cause error
        componentArray.deleteComponent(0);
        EXPECT_FALSE(componentArray.contains(0));

        componentArray.addComponent(0, component1);
        componentArray.addComponent(MAX_ENTITIES, component2);
        componentArray.addComponent(5, component2);
        componentArray.addComponent(1, component3);

        componentArray.deleteComponent(0);
        EXPECT_FALSE(componentArray.contains(0));
        componentArray.deleteComponent(MAX_ENTITIES);
        EXPECT_FALSE(componentArray.contains(MAX_ENTITIES));

        // invalid and not existing ids should not cause errors
        componentArray.deleteComponent(-1);
        componentArray.deleteComponent(MAX_ENTITIES+1);
        componentArray.deleteComponent(3);
        EXPECT_TRUE(componentArray.contains(5));
        EXPECT_TRUE(componentArray.contains(1));
    }

}