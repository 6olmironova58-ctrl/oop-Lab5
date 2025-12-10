#include <gtest/gtest.h>
#include "../include/stack.hpp"
#include "../include/custom_memory_resource.hpp"

TEST(CustomMemoryResourceTest, Basic) {
    CustomMemoryResource mr;
    void* ptr = mr.allocate(16, 8);
    EXPECT_NE(ptr, nullptr);
    mr.deallocate(ptr, 16, 8);
}

TEST(CustomMemoryResourceTest, ReuseMemory) {
    CustomMemoryResource mr;
    void* p1 = mr.allocate(16,8);
    mr.deallocate(p1, 16, 8);
    void* p2 = mr.allocate(16,8);
    EXPECT_EQ(p1, p2);
}

TEST(StackTest, Copy) {
    Stack<int> s1;
    s1.push(1);
    s1.push(2);
    Stack<int> s2(s1);
    EXPECT_EQ(s2.top(), 2);
    s2.pop();
    EXPECT_EQ(s2.top(), 1);
}

TEST(StackTest, Push_and_Top) {
    Stack<int> stack;
    stack.push(42);
    EXPECT_EQ(stack.top(), 42);
    EXPECT_EQ(stack.size(), 1);
}

TEST(StackTest, Pop) {
    Stack<int> stack;
    stack.push(10);
    stack.push(20);
    stack.pop();
    EXPECT_EQ(stack.top(), 10);
}

TEST(StackTest, Iterators) {
    Stack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    int sum = 0;
    for (const auto& val : stack)
        sum += val;
    EXPECT_EQ(sum, 6);
}

TEST(StackTest, ComplexType) {
    struct Point { int x, y; };
    Stack<Point> stack;
    stack.push({1, 2});
    stack.push({3, 4});
    EXPECT_EQ(stack.top().x, 3);
    EXPECT_EQ(stack.top().y, 4);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}