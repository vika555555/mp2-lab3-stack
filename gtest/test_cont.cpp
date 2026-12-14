#include "pch.h"

#include "D:\Git\tmp\mp2-lab3-stack\container\cont.h"
#include <iostream>
#include <stdexcept>

using namespace std;

TEST(Container, can_create_stack_with_positive_length) {
    ASSERT_NO_THROW(Container<int> s(5));
}

TEST(Container, can_create_stack_with_default_length) {
    ASSERT_NO_THROW(Container<int> s);
}

TEST(Container, cannot_create_a_stack_of_zero_size) {
    ASSERT_THROW(Container<int> s(0), out_of_range);
}

TEST(Container, cannot_create_stack_with_negative_length) {
    ASSERT_THROW(Container<int> s(-5), out_of_range);
}

TEST(Container, cannot_create_stack_with_too_large_length) {
    ASSERT_THROW(Container<int> s(100000001), out_of_range);
}

TEST(Container, created_container_is_empty) {
	Container<int> c(5);
	ASSERT_TRUE(c.IsEmpty());
	ASSERT_EQ(0, c.get_count());
}

TEST(Container, can_pushback_and_get_elements) {
	Container<int> c(5);
	c.pushback(10);
	c.pushback(20);

	ASSERT_FALSE(c.IsEmpty());
	ASSERT_EQ(2, c.get_count());
	ASSERT_EQ(10, c[0]);
	ASSERT_EQ(20, c[1]);
}

TEST(Container, can_automatically_reallocate_memory_on_pushback) {
	Container<int> c(2);
	c.pushback(1);
	c.pushback(2);
	ASSERT_NO_THROW(c.pushback(3)); 
	ASSERT_NO_THROW(c.pushback(4));

	ASSERT_EQ(4, c.get_count());
	ASSERT_EQ(3, c[2]);
	ASSERT_EQ(4, c[3]);
}

TEST(Container, can_change_element_by_index) {
	Container<int> c(5);
	c.pushback(10);
	c[0] = 55;
	ASSERT_EQ(55, c[0]);
}

TEST(Container, throws_when_index_out_of_range) {
	Container<int> c(5);
	c.pushback(10);

	ASSERT_ANY_THROW(c[-1]);
	ASSERT_ANY_THROW(c[1]); 
}

TEST(Container, can_get_and_modify_back_element) {
	Container<int> c(5);
	c.pushback(10);
	c.pushback(20);

	ASSERT_EQ(20, c.back());
	c.back() = 99;
	ASSERT_EQ(99, c[1]);
}

TEST(Container, throws_when_back_called_on_empty_container) {
	Container<int> c(5);
	ASSERT_ANY_THROW(c.back());
}

TEST(Container, can_clear_container) {
	Container<int> c(5);
	c.pushback(1);
	c.pushback(2);
	c.Clr();

	ASSERT_TRUE(c.IsEmpty());
	ASSERT_EQ(0, c.get_count());
	ASSERT_ANY_THROW(c[0]);
}

TEST(Container, can_copy_container) {
	Container<int> c1(5);
	c1.pushback(10);
	c1.pushback(20);

	Container<int> c2(c1);
	ASSERT_EQ(c1, c2);

	c2[0] = 999;
	ASSERT_NE(c1[0], c2[0]); 
}

TEST(Container, can_move_container) {
	Container<int> c1(5);
	c1.pushback(10);
	c1.pushback(20);

	Container<int> c2(std::move(c1));
	ASSERT_EQ(2, c2.get_count());
	ASSERT_EQ(10, c2[0]);
	ASSERT_TRUE(c1.IsEmpty());
}

TEST(Container, can_assign_container) {
	Container<int> c1(5);
	c1.pushback(10);
	c1.pushback(20);

	Container<int> c2(2);
	c2 = c1;
	ASSERT_EQ(c1, c2);

	c2 = c2; 
	ASSERT_EQ(2, c2.get_count());
}

TEST(Container, can_move_assign_container) {
	Container<int> c1(5);
	c1.pushback(10);
	c1.pushback(20);

	Container<int> c2(2);
	c2 = std::move(c1);
	ASSERT_EQ(2, c2.get_count());
	ASSERT_EQ(20, c2[1]);
	ASSERT_TRUE(c1.IsEmpty());
}

TEST(Container, equal_containers_return_true) {
	Container<int> c1(5), c2(5);
	c1.pushback(1);
	c1.pushback(2);
	c2.pushback(1);
	c2.pushback(2);

	ASSERT_TRUE(c1 == c2);
	ASSERT_FALSE(c1 != c2);
}

TEST(Container, not_equal_containers_return_false) {
	Container<int> c1(5), c2(5);
	c1.pushback(1);
	c2.pushback(2);

	ASSERT_FALSE(c1 == c2);
	ASSERT_TRUE(c1 != c2);
}

TEST(Container, can_output_container_to_stream) {
	Container<int> c(5);
	c.pushback(1);
	c.pushback(2);
	c.pushback(3);

	stringstream ss;
	ss << c;
	ASSERT_EQ("1 2 3 ", ss.str());
}
