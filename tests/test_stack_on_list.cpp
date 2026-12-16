// Copyright 2026 smvax

#include <gtest/gtest.h>
#include "../lib_stack_on_list/stack_on_list.h"

TEST(ClassStackOnList, can_create_with_size_cons) {
  TStackOnList<int> s(5);

  EXPECT_TRUE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.capacity(), 5);
}

TEST(ClassStackOnList, can_throw_when_creating_with_zero_size) {
  ASSERT_THROW(TStackOnList<int> s(0), std::invalid_argument);
}

TEST(ClassStackOnList, can_create_with_copy_cons) {
  TStackOnList<int> s1(3);
  s1.push(10);
  s1.push(20);
  TStackOnList<int> s2(s1);

  EXPECT_EQ(s2.capacity(), 3);
  EXPECT_FALSE(s2.is_empty());
  EXPECT_FALSE(s2.is_full());
  EXPECT_EQ(s2.pop(), 20);
  EXPECT_EQ(s2.pop(), 10);
  EXPECT_TRUE(s2.is_empty());

  EXPECT_FALSE(s1.is_empty());

  EXPECT_EQ(s1.capacity(), 3);
  EXPECT_EQ(s1.pop(), 20);
  EXPECT_EQ(s1.pop(), 10);
  EXPECT_TRUE(s1.is_empty());
}

TEST(ClassStackOnList, can_get_top) {
  TStackOnList<int> s(3);
  s.push(42);

  EXPECT_EQ(s.top(), 42);
  EXPECT_EQ(s.capacity(), 3);
  EXPECT_FALSE(s.is_empty());
  EXPECT_FALSE(s.is_full());
}

TEST(ClassStackOnList, can_set_top) {
  TStackOnList<int> s(3);
  s.push(42);

  s.top() = 52;

  EXPECT_EQ(s.top(), 52);
  EXPECT_EQ(s.capacity(), 3);
  EXPECT_FALSE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.pop(), 52);
  EXPECT_TRUE(s.is_empty());
}

TEST(ClassStackOnList, can_throw_when_get_top_in_empty) {
  TStackOnList<int> s(3);

  ASSERT_THROW(s.top(), std::underflow_error);
}

TEST(ClassStackOnList, can_push) {
  TStackOnList<int> s(2);

  EXPECT_TRUE(s.is_empty());

  s.push(1);

  EXPECT_EQ(s.capacity(), 2);
  EXPECT_FALSE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.top(), 1);

  s.push(2);

  EXPECT_EQ(s.capacity(), 2);
  EXPECT_FALSE(s.is_empty());
  EXPECT_TRUE(s.is_full());
  EXPECT_EQ(s.top(), 2);
}

TEST(ClassStackOnList, can_throw_when_push_in_full) {
  TStackOnList<int> s(2);
  s.push(1);
  s.push(2);

  ASSERT_THROW(s.push(3), std::overflow_error);

  EXPECT_EQ(s.capacity(), 2);
  EXPECT_FALSE(s.is_empty());
  EXPECT_TRUE(s.is_full());
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.pop(), 1);
}

TEST(ClassStackOnList, can_pop) {
  TStackOnList<int> s(3);
  s.push(100);
  s.push(200);

  EXPECT_EQ(s.capacity(), 3);
  EXPECT_FALSE(s.is_empty());
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.pop(), 200);
  EXPECT_EQ(s.top(), 100);

  EXPECT_EQ(s.pop(), 100);
  EXPECT_EQ(s.capacity(), 3);
  EXPECT_TRUE(s.is_empty());
  EXPECT_FALSE(s.is_full());
}

TEST(ClassStackOnList, can_throw_when_pop_in_empty) {
  TStackOnList<int> s(3);

  ASSERT_THROW(s.pop(), std::underflow_error);
}

TEST(ClassStackOnList, can_combinate_push_and_pop) {
  TStackOnList<int> s(3);
  s.push(1);
  s.push(2);
  s.push(3);

  EXPECT_TRUE(s.is_full());
  EXPECT_EQ(s.top(), 3);
  EXPECT_EQ(s.pop(), 3);
  EXPECT_FALSE(s.is_full());
  EXPECT_EQ(s.top(), 2);

  s.push(4);
  EXPECT_TRUE(s.is_full());

  EXPECT_EQ(s.pop(), 4);
  EXPECT_EQ(s.pop(), 2);
  EXPECT_EQ(s.pop(), 1);
  EXPECT_TRUE(s.is_empty());

  s.push(5);
  EXPECT_EQ(s.top(), 5);
  EXPECT_EQ(s.pop(), 5);
  EXPECT_TRUE(s.is_empty());
}

TEST(ClassStackOnList, can_get_size_in_empty) {
  TStackOnList<int> s(3);

  EXPECT_EQ(s.size(), 0);
}

TEST(ClassStackOnList, can_get_size_in_non_empty) {
  TStackOnList<int> s(3);
  s.push(99);

  EXPECT_EQ(s.size(), 1);
}
