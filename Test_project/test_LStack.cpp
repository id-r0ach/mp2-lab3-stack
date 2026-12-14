#include "..\LStack.h"

#include "gtest.h"

TEST(LStack, can_create_stack) {
	ASSERT_NO_THROW(LStack<int> stack);
}

TEST(LStack, can_push_element) {
	LStack<int> stack;
	ASSERT_NO_THROW(stack.push(1));
}

TEST(LStack, can_pop_element) {
	LStack<int> stack;
	stack.push(1);
	ASSERT_NO_THROW(stack.pop());
}

TEST(LStack, pop_returns_pushed_element) {
	LStack<int> stack;
	stack.push(1);
	ASSERT_EQ(stack.pop(), 1);
}

TEST(LStack, top_returns_pushed_element) {
	LStack<int> stack;
	stack.push(1);
	ASSERT_EQ(stack.top(), 1);
}

TEST(LStack, stack_is_empty_after_popping_last_element) {
	LStack<int> stack;
	stack.push(1);
	ASSERT_EQ(stack.pop(), 1);
	ASSERT_TRUE(stack.isEmpty());
}

TEST(LStack, pop_follows_lifo_order) {
	LStack<int> stack;
	stack.push(1);
	stack.push(2);
	stack.push(3);
	ASSERT_EQ(stack.pop(), 3);
	ASSERT_EQ(stack.pop(), 2);
	ASSERT_EQ(stack.pop(), 1);
	ASSERT_TRUE(stack.isEmpty());
}

TEST(LStack, top_does_not_remove_element) {
	LStack<int> stack;
	stack.push(1);
	ASSERT_EQ(stack.top(), 1);
	ASSERT_EQ(stack.pop(), 1);
	ASSERT_TRUE(stack.isEmpty());
}

TEST(LStack, throws_when_pop_from_empty_stack) {
	LStack<int> stack;
	ASSERT_ANY_THROW(stack.pop());
}

TEST(LStack, throws_when_top_from_empty_stack) {
	LStack<int> stack;
	ASSERT_ANY_THROW(stack.top());
}

TEST(LStack, new_stack_is_empty) {
	LStack<int> stack;
	ASSERT_TRUE(stack.isEmpty());
}

TEST(LStack, stack_with_element_is_not_empty) {
	LStack<int> stack;
	stack.push(1);
	ASSERT_FALSE(stack.isEmpty());
}

TEST(LStack, can_copy_empty_stack) {
	LStack<int> stack;
	ASSERT_NO_THROW(LStack<int> tmp(stack));
}

TEST(LStack, copied_empty_stack_is_empty) {
	LStack<int> stack;
	LStack<int> tmp(stack);
	ASSERT_TRUE(tmp.isEmpty());
}

TEST(LStack, copied_stack_has_same_top_element) {
	LStack<int> stack;
	stack.push(1);
	LStack<int> tmp(stack);
	ASSERT_EQ(tmp.top(), stack.top());
}

TEST(LStack, copied_stack_has_same_elements_order) {
	LStack<int> stack;
	stack.push(1);
	stack.push(2);
	stack.push(3);
	LStack<int> tmp(stack);
	ASSERT_EQ(tmp.pop(), stack.pop());
	ASSERT_EQ(tmp.pop(), stack.pop());
	ASSERT_EQ(tmp.pop(), stack.pop());
}

TEST(LStack, copied_stack_has_independent_memory) {
	LStack<int> stack;
	stack.push(1);
	LStack<int> tmp(stack);
	stack.push(2);
	ASSERT_EQ(stack.pop(), 2);
	ASSERT_EQ(stack.pop(), 1);
	ASSERT_TRUE(stack.isEmpty());
	ASSERT_EQ(tmp.pop(), 1);
	ASSERT_TRUE(tmp.isEmpty());
}

TEST(LStack, can_assign_stack_to_itself) {
	LStack<int> stack;
	stack.push(1);
	stack.push(2);
	ASSERT_NO_THROW(stack = stack);
	ASSERT_EQ(stack.pop(), 2);
	ASSERT_EQ(stack.pop(), 1);
}

TEST(LStack, can_copy_construct_via_assignment_syntax) {
	LStack<int> stack, tmp;
	stack.push(1);
	stack.push(2);
	stack.push(3);
	tmp = stack;
	ASSERT_EQ(tmp.pop(), stack.pop());
	ASSERT_EQ(tmp.pop(), stack.pop());
	ASSERT_EQ(tmp.pop(), stack.pop());
}

TEST(LStack, can_assign_non_empty_stack_to_non_empty) {
	LStack<int> stack, tmp;
	stack.push(1);
	stack.push(2);
	stack.push(3);
	tmp.push(10);
	tmp.push(11);
	tmp.push(12);
	tmp = stack;
	ASSERT_EQ(tmp.pop(), stack.pop());
	ASSERT_EQ(tmp.pop(), stack.pop());
	ASSERT_EQ(tmp.pop(), stack.pop());
}

TEST(LStack, can_assign_empty_stack_to_non_empty) {
	LStack<int> stack, tmp;
	stack.push(1);
	stack.push(2);
	stack.push(3);
	stack = tmp;
	ASSERT_TRUE(stack.isEmpty());
	ASSERT_TRUE(tmp.isEmpty());
}