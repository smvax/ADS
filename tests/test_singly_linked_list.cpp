// Copyright 2026 smvax

#include <gtest/gtest.h>
#include <utility>
#include "../lib_singly_linked_list/singly_linked_list.h"

TEST(ClassSinglyLinkedList, can_create_with_default_constructor) {
  TSLList<int> l;

  EXPECT_TRUE(l.is_empty());
  EXPECT_EQ(l.size(), 0);
  EXPECT_EQ(l.head(), nullptr);
  EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_create_with_initializer_list) {
  TSLList<int> l = {1, 2, 3};

  EXPECT_FALSE(l.is_empty());
  EXPECT_EQ(l.size(), 3);
  EXPECT_NE(l.head(), nullptr);
  EXPECT_NE(l.tail(), nullptr);
  EXPECT_EQ(l.head()->data, 1);
  EXPECT_EQ(l.tail()->data, 3);
}

TEST(ClassSinglyLinkedList, can_create_with_copy_constructor) {
  TSLList<int> l1 = {1, 2, 3};
  TSLList<int> l2(l1);

  EXPECT_EQ(l1, l2);

  l1.pop_front();

  EXPECT_EQ(l1.size(), 2);
  EXPECT_EQ(l2.size(), 3);
}

TEST(ClassSinglyLinkedList, can_default_assign) {
  TSLList<int> l1 = {1, 2, 3};
  TSLList<int> l2;
  l2 = l1;

  EXPECT_EQ(l1, l2);

  l1.pop_front();

  EXPECT_EQ(l1.size(), 2);
  EXPECT_EQ(l2.size(), 3);
}

TEST(ClassSinglyLinkedList, can_create_with_move_constructor) {
  TSLList<int> l1 = {1, 2, 3};
  TSLList<int> l2(std::move(l1));

  EXPECT_EQ(l2.size(), 3);
  EXPECT_TRUE(l1.is_empty());
  EXPECT_EQ(l1.head(), nullptr);
  EXPECT_EQ(l1.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_move_assign) {
  TSLList<int> l1 = {1, 2, 3};
  TSLList<int> l2;
  l2 = std::move(l1);

  EXPECT_EQ(l2.size(), 3);
  EXPECT_TRUE(l1.is_empty());
  EXPECT_EQ(l1.head(), nullptr);
  EXPECT_EQ(l1.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_push_front) {
  TSLList<int> l;
  l.push_front(10);

  EXPECT_EQ(l.head()->data, 10);
  EXPECT_EQ(l.tail()->data, 10);
  EXPECT_EQ(l.size(), 1);

  l.push_front(20);

  EXPECT_EQ(l.head()->data, 20);
  EXPECT_EQ(l.tail()->data, 10);
  EXPECT_EQ(l.size(), 2);
}

TEST(ClassSinglyLinkedList, can_push_back) {
  TSLList<int> l;
  l.push_back(10);
  EXPECT_EQ(l.head()->data, 10);
  EXPECT_EQ(l.tail()->data, 10);
  EXPECT_EQ(l.size(), 1);

  l.push_back(20);
  EXPECT_EQ(l.head()->data, 10);
  EXPECT_EQ(l.tail()->data, 20);
  EXPECT_EQ(l.size(), 2);
}

TEST(ClassSinglyLinkedList, can_insert_by_index) {
  TSLList<int> l = {1, 3};
  TNode<int>* inserted = l.insert(2, 1);

  EXPECT_NE(inserted, nullptr);
  EXPECT_EQ(inserted->data, 2);
  EXPECT_EQ(l.size(), 3);

  l.insert(0, static_cast<size_t>(0));
  // comp can think that 0 is nullptr

  EXPECT_EQ(l.head()->data, 0);

  l.insert(4, l.size());

  EXPECT_EQ(l.tail()->data, 4);

  TSLList<int> expected = {0, 1, 2, 3, 4};
  EXPECT_EQ(l, expected);
}

TEST(ClassSinglyLinkedList, can_throw_when_insert_by_index_out_of_range) {
  TSLList<int> l = {1, 2};
  EXPECT_THROW(l.insert(10, 5), std::out_of_range);
}

TEST(ClassSinglyLinkedList, can_insert_by_node_pointer) {
  TSLList<int> l = {10, 20, 30};
  TNode<int>* mid_node = l.find(20);

  EXPECT_NE(mid_node, nullptr);

  TNode<int>* inserted = l.insert(25, mid_node);

  EXPECT_NE(inserted, nullptr);
  EXPECT_EQ(inserted->data, 25);
  EXPECT_EQ(l.size(), 4);

  TSLList<int> expected1 = {10, 20, 25, 30};

  EXPECT_EQ(l, expected1);

  TNode<int>* tail_node = l.tail();
  TNode<int>* new_tail = l.insert(40, tail_node);

  EXPECT_EQ(l.tail(), new_tail);
  EXPECT_EQ(l.tail()->data, 40);

  TSLList<int> expected2 = {10, 20, 25, 30, 40};
  EXPECT_EQ(l, expected2);
}

TEST(ClassSinglyLinkedList, can_throw_when_insert_by_wrong_node) {
  TSLList<int> l = {10, 20};
  TNode<int> foreign_node(100);

  EXPECT_THROW(l.insert(50, &foreign_node), std::logic_error);
  EXPECT_THROW(l.insert(50, nullptr), std::logic_error);
}

TEST(ClassSinglyLinkedList, can_pop_front) {
  TSLList<int> l = {1, 2, 3};

  EXPECT_EQ(l.pop_front(), 1);
  EXPECT_EQ(l.head()->data, 2);
  EXPECT_EQ(l.size(), 2U);

  EXPECT_EQ(l.pop_front(), 2);
  EXPECT_EQ(l.pop_front(), 3);
  EXPECT_TRUE(l.is_empty());
  EXPECT_EQ(l.head(), nullptr);
  EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_pop_back) {
  TSLList<int> l = {1, 2, 3};

  EXPECT_EQ(l.pop_back(), 3);
  EXPECT_EQ(l.tail()->data, 2);
  EXPECT_EQ(l.size(), 2U);

  EXPECT_EQ(l.pop_back(), 2);
  EXPECT_EQ(l.pop_back(), 1);
  EXPECT_TRUE(l.is_empty());
  EXPECT_EQ(l.head(), nullptr);
  EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_throw_when_pop_in_empty) {
  TSLList<int> l;

  EXPECT_THROW(l.pop_front(), std::underflow_error);
  EXPECT_THROW(l.pop_back(), std::underflow_error);
}

TEST(ClassSinglyLinkedList, can_erase_by_index) {
  TSLList<int> l = {10, 20, 30, 40};

  EXPECT_EQ(l.erase(1), 20);
  EXPECT_EQ(l.size(), 3U);

  EXPECT_EQ(l.erase(0), 10);
  EXPECT_EQ(l.erase(l.size() - 1), 40);

  EXPECT_EQ(l.head()->data, 30);
  EXPECT_EQ(l.tail()->data, 30);
  EXPECT_EQ(l.size(), 1U);
}

TEST(ClassSinglyLinkedList, can_throw_when_erase_out_of_range) {
  TSLList<int> l = {1, 2};

  EXPECT_THROW(l.erase(2), std::out_of_range);
}

TEST(ClassSinglyLinkedList, can_find_node) {
  TSLList<int> l = {10, 20, 30};
  TNode<int>* node = l.find(20);

  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->data, 20);

  TNode<int>* not_found = l.find(100);

  EXPECT_EQ(not_found, nullptr);
}

TEST(ClassSinglyLinkedList, can_compare_lists) {
  TSLList<int> l1 = {1, 2, 3};
  TSLList<int> l2 = {1, 2, 4};
  TSLList<int> l3 = {1, 2, 3};

  EXPECT_TRUE(l1 != l2);
  EXPECT_FALSE(l1 != l1);
  EXPECT_TRUE(l1 == l3);
}

TEST(ClassIteratorForSLL, can_use_begin_and_end) {
  TSLList<int> l = {10, 20, 30};
  TSLList<int>::iterator it = l.begin();

  EXPECT_EQ(*it, 10);
  EXPECT_TRUE(it != l.end());
}

TEST(ClassIteratorForSLL, can_modify_elements_via_iterator) {
  TSLList<int> l = {1, 2, 3};
  TSLList<int>::iterator it = l.begin();
  *it = 10;

  EXPECT_EQ(l.head()->data, 10);
}

TEST(ClassIteratorForSLL, can_use_prefix_increment) {
  TSLList<int> l = {10, 20, 30};
  TSLList<int>::iterator it = l.begin();
  TSLList<int>::iterator ref = ++it;

  EXPECT_EQ(*it, 20);
  EXPECT_EQ(*ref, 20);
}

TEST(ClassIteratorForSLL, can_use_postfix_increment) {
  TSLList<int> l = {10, 20, 30};
  TSLList<int>::iterator it = l.begin();
  TSLList<int>::iterator old = it++;

  EXPECT_EQ(*old, 10);
  EXPECT_EQ(*it, 20);
}

TEST(ClassIteratorForSLL, can_use_addition_assignment_offset) {
  TSLList<int> l = {10, 20, 30, 40};
  TSLList<int>::iterator it = l.begin();
  it += 2;

  EXPECT_EQ(*it, 30);
}

TEST(ClassIteratorForSLL, can_use_addition_operator_offset) {
  TSLList<int> l = {10, 20, 30, 40};
  TSLList<int>::iterator offset_it = l.begin() + 3;

  EXPECT_EQ(*offset_it, 40);
}

TEST(ClassIteratorForSLL, can_use_addition_assignment_operator_offset_out) {
  TSLList<int> l = {10, 20, 30, 40};
  TSLList<int>::iterator offset_it = l.begin() + 10;
  TSLList<int>::iterator out_it;

  EXPECT_EQ(offset_it, out_it);
}

TEST(ClassIteratorForSLL, can_compare_iterators) {
  TSLList<int> l = {10, 20};
  TSLList<int>::iterator it1 = l.begin();
  TSLList<int>::iterator it2 = l.begin();

  EXPECT_TRUE(it1 == it2);

  ++it2;

  EXPECT_TRUE(it1 != it2);
}

TEST(ClassIteratorForSLL, can_work_with_range_based_for) {
  TSLList<int> l = {1, 2, 3};
  int sum = 0;
  for (int val : l) {
    sum += val;
  }

  EXPECT_EQ(sum, 6);
}

TEST(ClassIteratorForSLL, can_use_const_iterator) {
  const TSLList<int> l = {100, 200};
  TSLList<int>::const_iterator it = l.cbegin();

  EXPECT_EQ(*it, 100);
  EXPECT_TRUE(it != l.cend());
}
