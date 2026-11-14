#include <gtest/gtest.h>
#include <sparseSet.h>

TEST(SparseSetTest, ConstructorTest) {
    auto set = SparseSet(32);
    EXPECT_EQ(set.getMaxValue(), 32);
    EXPECT_EQ(set.getSparseSet().size(), 32+1);
    EXPECT_EQ(set.getDenseSet().size(), 0);
    set.print();
}

TEST(SparseSetTest, EqualsTest) {
    auto set1 = SparseSet(32);
    auto set2 = SparseSet(32);
    EXPECT_EQ(set1, set2); // testing equals
    set1.insertValue(10);
    EXPECT_FALSE(set1 == set2);
    set2.insertValue(10);
    EXPECT_EQ(set1, set2); // testing equals
    set1.print();
    set2.print();
}

TEST(SparseSetTest, ValueValidTest) {
    auto set = SparseSet(16);
    EXPECT_TRUE(set.validValue(0));
    EXPECT_TRUE(set.validValue(16));
    EXPECT_TRUE(set.validValue(8));
    EXPECT_FALSE(set.validValue(-1));
    EXPECT_FALSE(set.validValue(17));
    set.print();
}

TEST(SparseSetTest, InsertTest) {
    constexpr int VALID_NUMS_SIZE = 4;
    constexpr int VALID_NUMS[] = {1, 2, 0, 8};
    constexpr int MAX_VALUE = 8;

    SparseSet set = SparseSet(MAX_VALUE);
    for (int n : VALID_NUMS) {
        bool insertWorked = set.insertValue(n);
        EXPECT_TRUE(insertWorked);
    }

    constexpr int IDENTICAL_VALID_NUM = VALID_NUMS[0];
    set.insertValue(IDENTICAL_VALID_NUM);

    constexpr int INVALID_NUMS[] = {-1, 9, INT_MAX};
    for (int n : INVALID_NUMS) {
        bool insertWorked = set.insertValue(n);
        EXPECT_FALSE(insertWorked);
    }

    EXPECT_EQ(set.getNumElements(), VALID_NUMS_SIZE);
    for (int i = 0; i < VALID_NUMS_SIZE; i++) {
        if (set.validValue(VALID_NUMS[i])) {
            EXPECT_EQ(set.getSparseSet()[VALID_NUMS[i]], i);
        }
    }

    set.print();
}

TEST(SparseSetTest, SearchValueTest) {
    constexpr int NUMS[] = {15, 16, 0, 17, -1, 8};
    constexpr int MAX_VALUE = 16;

    SparseSet set = SparseSet(MAX_VALUE);
    set.searchValue(0);
    for (int n : NUMS) {
        set.insertValue(n);
    }

    for (int n : NUMS) {
        if (set.validValue(n)) {
            EXPECT_EQ(set.searchValue(n), n);
        } else {
            EXPECT_EQ(set.searchValue(n), -1);
        }
    }

    EXPECT_EQ(set.searchValue(5), -1);
    set.print();
}

TEST(SparseSetTest, SearchIndexTest) {
    constexpr int NUMS[] = {15, 16, 0, 17, -1, 8};
    constexpr int MAX_VALUE = 16;

    SparseSet set = SparseSet(MAX_VALUE);
    set.searchIndex(0);
    for (int n : NUMS) {
        set.insertValue(n);
    }

    EXPECT_EQ(set.searchIndex(15), 0);
    EXPECT_EQ(set.searchIndex(16), 1);
    EXPECT_EQ(set.searchIndex(0), 2);
    EXPECT_EQ(set.searchIndex(17), -1);
    EXPECT_EQ(set.searchIndex(-1), -1);
    EXPECT_EQ(set.searchIndex(8), 3);
    set.print();
}

TEST(SparseSetTest, DeleteTest) {
    constexpr int INSERT_NUMS[] = {15, 16, 0, 8};
    constexpr int MAX_VALUE = 16;

    SparseSet set = SparseSet(MAX_VALUE);
    set.deleteValue(0);
    for (int n : INSERT_NUMS) {
        set.insertValue(n);
    }

    constexpr int DELETE_NUMS1[] = {15, 16};
    constexpr int DELETE_NUMS_NOT_EXISTING[] = {2, 4};
    constexpr int DELETE_NUMS2[] = {0, 8};
    constexpr int DELETE_NUMS_INVALID[] = {-1, 17};
    for (int n : DELETE_NUMS1) {
        bool deleteWorked = set.deleteValue(n);
        EXPECT_TRUE(deleteWorked);
    }
    for (int n : DELETE_NUMS_NOT_EXISTING) {
        bool deleteWorked = set.deleteValue(n);
        EXPECT_FALSE(deleteWorked);
    }
    EXPECT_EQ(set.getNumElements(), 2);
    EXPECT_EQ(set.getMaxValue(), MAX_VALUE);
    EXPECT_EQ(set.searchValue(INSERT_NUMS[0]), -1);
    EXPECT_EQ(set.searchValue(INSERT_NUMS[1]), -1);
    EXPECT_EQ(set.searchValue(INSERT_NUMS[2]), INSERT_NUMS[2]);
    EXPECT_EQ(set.searchValue(INSERT_NUMS[3]), INSERT_NUMS[3]);

    for (int n : DELETE_NUMS_INVALID) {
        bool deleteWorked = set.deleteValue(n);
        EXPECT_FALSE(deleteWorked);
    }
    for (int n : DELETE_NUMS2) {
        bool deleteWorked = set.deleteValue(n);
        EXPECT_TRUE(deleteWorked);
    }
    EXPECT_EQ(set.getNumElements(), 0);
    set.print();
}

TEST(SparseSetTest, ResizeTest) {
    int MAX_VAL = 16;
    SparseSet set = SparseSet(MAX_VAL);
    EXPECT_EQ(set.getSparseSet().size(), MAX_VAL+1);
    EXPECT_EQ(set.getMaxValue(), MAX_VAL);

    set.insertValue(0);
    set.insertValue(8);
    set.insertValue(16);

    // resize to make it larger
    MAX_VAL = 32;
    set.resize(MAX_VAL);
    set.insertValue(32);
    EXPECT_EQ(set.getSparseSet().size(), MAX_VAL+1);
    EXPECT_EQ(set.getMaxValue(), MAX_VAL);
    EXPECT_EQ(set.getDenseSet().size(), 4);
    EXPECT_EQ(set.getNumElements(), 4);
    EXPECT_EQ(set.searchValue(0), 0);
    EXPECT_EQ(set.searchValue(8), 8);
    EXPECT_EQ(set.searchValue(16), 16);
    EXPECT_EQ(set.searchValue(32), 32);

    // resize to make it smaller
    MAX_VAL = 8;
    set.resize(MAX_VAL);
    set.insertValue(32);
    EXPECT_EQ(set.getSparseSet().size(), MAX_VAL+1);
    EXPECT_EQ(set.getMaxValue(), MAX_VAL);
    EXPECT_EQ(set.getDenseSet().size(), 2);
    EXPECT_EQ(set.getNumElements(), 2);
    EXPECT_EQ(set.searchValue(0), 0);
    EXPECT_EQ(set.searchValue(8), 8);
    EXPECT_EQ(set.searchValue(16), -1);
    EXPECT_EQ(set.searchValue(32), -1);
    set.print();
}

TEST(SparseSetTest, ClearTest) {
    int MAX_VAL = 16;
    SparseSet set = SparseSet(MAX_VAL);

    set.insertValue(0);
    set.insertValue(5);
    set.insertValue(7);
    set.insertValue(2);
    set.insertValue(1);
    set.insertValue(16);

    set.clear();
    EXPECT_EQ(set.getNumElements(), 0);
    EXPECT_EQ(set.getMaxValue(), MAX_VAL);
    EXPECT_EQ(set.getDenseSet().size(), 0);
    EXPECT_EQ(set.getSparseSet().size(), MAX_VAL+1);

    for (int i = 0; i < MAX_VAL+1; i++) {
        EXPECT_EQ(set.getSparseSet()[i], -1);
    }

    set.print();
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
