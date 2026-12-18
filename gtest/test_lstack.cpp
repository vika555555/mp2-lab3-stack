#include "pch.h"

#include "D:\Git\tmp\mp2-lab3-stack\lstack\stack.h"
#include <iostream>
#include <stdexcept>

using namespace std;

TEST(LStack, can_create_stack) {
    ASSERT_NO_THROW(LStack<int> s);
}

TEST(LStack, can_create_copied_stack) {
    LStack<int> s1;
    s1.push(10);
    s1.push(20);

    ASSERT_NO_THROW({ LStack<int> s2_temp(s1); });
    LStack<int> s2(s1);
    EXPECT_EQ(s1, s2);

    s2.pop();
    EXPECT_NE(s1, s2);
    EXPECT_EQ(20, s1.top());
}

TEST(LStack, move_constructor_moves_elements) {
    LStack<int> s;
    s.push(1);
    s.push(2);
    LStack<int> s1(move(s));
    ASSERT_EQ(s1.pop(), 2);
    ASSERT_EQ(s1.pop(), 1);
    ASSERT_TRUE(s1.IsEmpty());
}

TEST(LStack, move_constructor_zeroed_out_the_original_element) {
    LStack<int> s;
    s.push(1);
    s.push(2);
    LStack<int> s1(move(s));
    ASSERT_TRUE(s.IsEmpty());
}

TEST(LStack, can_move_the_empty_stack) {
    LStack<int> s;
    LStack<int> s1 = move(s);
    ASSERT_TRUE(s1.IsEmpty());
}

TEST(LStack, move_operator_moves_elements) {
    LStack<int> s1, s2;
    s1.push(1);
    s1.push(2);
    s2.push(3);
    s2 = move(s1);
    ASSERT_EQ(s2.pop(), 2);
    ASSERT_EQ(s2.pop(), 1);
    ASSERT_TRUE(s2.IsEmpty());
}

TEST(LStack, move_operator_zeroed_out_the_original_element) {
    LStack<int> s1, s2;
    s1.push(1);
    s2 = move(s1);
    ASSERT_TRUE(s1.IsEmpty());
}

TEST(LStack, move_operator_is_assigned_to_itself) {
    LStack<int> s;
    s.push(10);
    ASSERT_NO_THROW(s = move(s));
    ASSERT_FALSE(s.IsEmpty());
    ASSERT_EQ(s.top(), 10);
}

TEST(LStack, new_stack_is_empty) {
    LStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_FALSE(s.IsFull());
}

TEST(LStack, stack_with_elements_is_not_empty) {
    LStack<int> s;
    s.push(1);
    EXPECT_FALSE(s.IsEmpty());
}

TEST(LStack, can_push_element) {
    LStack<int> s;
    ASSERT_NO_THROW(s.push(42));
}

TEST(LStack, can_push_and_pop_element) {
    LStack<int> s;
    s.push(42);
    EXPECT_EQ(42, s.pop());
}

TEST(LStack, stack_order_is_lifo) {
    LStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(3, s.pop());
    EXPECT_EQ(2, s.pop());
    EXPECT_EQ(1, s.pop());
}

TEST(LStack, cannot_pop_from_empty_stack) {
    LStack<int> s;
    ASSERT_ANY_THROW(s.pop());
}

TEST(LStack, can_get_element_from_the_top_of_the_stack_without_modifying_the_stack) {
    LStack<int> s;
    s.push(10);
    s.push(20);
    EXPECT_EQ(20, s.top());
    EXPECT_FALSE(s.IsEmpty());
    EXPECT_EQ(20, s.pop());
}

TEST(LStack, cannot_get_top_element_from_an_empty_stack) {
    LStack<int> s;
    ASSERT_ANY_THROW(s.top());
}

TEST(LStack, can_clear_stack) {
    LStack<int> s;
    s.push(1);
    s.push(2);

    s.Clr();

    EXPECT_TRUE(s.IsEmpty());
}

TEST(LStack, equal_stacks_are_equal) {
    LStack<int> s1;
    s1.push(10);
    s1.push(20);

    LStack<int> s2;
    s2.push(10);
    s2.push(20);

    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 != s2);
}

TEST(LStack, different_stacks_are_not_equal) {
    LStack<int> s1;
    s1.push(10);

    LStack<int> s2;
    s2.push(20);

    EXPECT_FALSE(s1 == s2);
    EXPECT_TRUE(s1 != s2);
}

TEST(LStack, can_assign_stack_to_itself) {
    LStack<int> s;
    s.push(1);

    ASSERT_NO_THROW(s = s);
    EXPECT_EQ(1, s.top());
}

TEST(LStack, can_assign_stacks) {
    LStack<int> s1;
    s1.push(5);
    s1.push(15);

    LStack<int> s2;
    s2.push(99);
    s2 = s1;

    EXPECT_EQ(s1, s2);
}