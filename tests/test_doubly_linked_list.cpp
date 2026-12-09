// Copyright 2026 smvax

#include <gtest/gtest.h>
#include "../lib_doubly_linked_list/doubly_linked_list.h"

TEST(ClassTDLLTest, can_create_with_default_cons) {
  TDoublyLinkedList<int> list;
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.get_size(), 0);
}

TEST(ClassTDLLTest, PushFrontAndBack) {
  TDoublyLinkedList<int> list;
  list.push_front(10);
  list.push_back(20);
  list.push_front(5);

  EXPECT_EQ(list.get_size(), 3);
  EXPECT_FALSE(list.is_empty());

  EXPECT_EQ(list.pop_front(), 5);
  EXPECT_EQ(list.pop_back(), 20);
  EXPECT_EQ(list.pop_front(), 10);
  EXPECT_TRUE(list.is_empty());
}

TEST(ClassTDLLTest, InsertMethods) {
  TDoublyLinkedList<int> list;
  list.push_back(10);
  TNode<int>* tailNode = list.push_back(30);

  list.insert(20, 1);
  list.insert(40, tailNode);

  EXPECT_EQ(list.get_size(), 4);

  EXPECT_EQ(list.pop_front(), 10);
  EXPECT_EQ(list.pop_front(), 20);
  EXPECT_EQ(list.pop_front(), 30);
  EXPECT_EQ(list.pop_front(), 40);
}

TEST(ClassTDLLTest, EraseMethods) {
  TDoublyLinkedList<int> list;
  list.push_back(10);
  TNode<int>* nodeToDelete = list.push_back(20);
  list.push_back(30);

  EXPECT_EQ(list.erase(nodeToDelete), 20);
  EXPECT_EQ(list.get_size(), 2);

  EXPECT_EQ(list.erase(static_cast<size_t>(1)), 30);
  EXPECT_EQ(list.pop_front(), 10);
}

TEST(ClassTDLLTest, ExceptionHandling) {
  TDoublyLinkedList<int> list;
  EXPECT_THROW(list.pop_front(), std::logic_error);
  EXPECT_THROW(list.pop_back(), std::logic_error);

  list.push_back(10);
  EXPECT_THROW(list.insert(100, 5), std::out_of_range);
  EXPECT_THROW(list.erase(5), std::out_of_range);
}

TEST(ClassIteratorForDLLTest, ForwardIteration) {
  TDoublyLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto it = list.begin();

  EXPECT_EQ(*it, 1);
  EXPECT_EQ(*(++it), 2);

  auto oldIt = it++;
  EXPECT_EQ(*oldIt, 2);
  EXPECT_EQ(*it, 3);

  ++it;
  EXPECT_EQ(it, list.end());
}

TEST(ClassIteratorForDLLTest, BackwardIteration) {
  TDoublyLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto it = list.begin();
  it += 2;

  EXPECT_EQ(*it, 3);
  EXPECT_EQ(*(--it), 2);

  auto oldIt = it--;
  EXPECT_EQ(*oldIt, 2);
  EXPECT_EQ(*it, 1);
}

TEST(ClassIteratorForDLLTest, IteratorArithmetic) {
  TDoublyLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  auto it = list.begin();

  it += 2;
  EXPECT_EQ(*it, 3);

  auto result = list.begin() + 1;
  EXPECT_EQ(*result, 2);
}

TEST(ClassIteratorForDLLTest, ConstIterator) {
  TDoublyLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  const TDoublyLinkedList<int>& constList = list;

  auto c_it = constList.cbegin();
  EXPECT_EQ(*c_it, 1);

  EXPECT_NE(c_it, constList.cend());
}
