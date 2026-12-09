// Copyright 2026 smvax

#include <gtest/gtest.h>
#include <utility>
#include "../lib_doubly_linked_list/doubly_linked_list.h"

TEST(ClassDoublyLinkedList, can_create_with_default_constructor) {
  TDLL<int> l;

  EXPECT_TRUE(l.is_empty());
  EXPECT_EQ(l.size(), 0);
  EXPECT_EQ(l.head(), nullptr);
  EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassDoublyLinkedList, can_create_with_initializer_list) {
  TDLL<int> l = {1, 2, 3};

  EXPECT_FALSE(l.is_empty());
  EXPECT_EQ(l.size(), 3);
  EXPECT_NE(l.head(), nullptr);
  EXPECT_NE(l.tail(), nullptr);
  EXPECT_EQ(l.head()->data, 1);
  EXPECT_EQ(l.tail()->data, 3);
}

TEST(ClassDoublyLinkedList, can_create_with_copy_constructor) {
  TDLL<int> l1 = {1, 2, 3};
  TDLL<int> l2(l1);

  EXPECT_EQ(l1, l2);

  l1.pop_front();

  EXPECT_EQ(l1.size(), 2);
  EXPECT_EQ(l2.size(), 3);
}

TEST(ClassDoublyLinkedList, can_default_assign) {
  TDLL<int> l1 = {1, 2, 3};
  TDLL<int> l2;
  l2 = l1;

  EXPECT_EQ(l1, l2);

  l1.pop_front();

  EXPECT_EQ(l1.size(), 2);
  EXPECT_EQ(l2.size(), 3);
}

TEST(ClassDoublyLinkedList, can_create_with_move_constructor) {
  TDLL<int> l1 = {1, 2, 3};
  TDLL<int> l2(std::move(l1));

  EXPECT_EQ(l2.size(), 3);
  EXPECT_TRUE(l1.is_empty());
  EXPECT_EQ(l1.head(), nullptr);
  EXPECT_EQ(l1.tail(), nullptr);
}

TEST(ClassDoublyLinkedList, can_move_assign) {
  TDLL<int> l1 = {1, 2, 3};
  TDLL<int> l2;
  l2 = std::move(l1);

  EXPECT_EQ(l2.size(), 3);
  EXPECT_TRUE(l1.is_empty());
  EXPECT_EQ(l1.head(), nullptr);
  EXPECT_EQ(l1.tail(), nullptr);
}

TEST(ClassDoublyLinkedList, can_push_front) {
  TDLL<int> l;
  l.push_front(10);

  EXPECT_EQ(l.head()->data, 10);
  EXPECT_EQ(l.tail()->data, 10);
  EXPECT_EQ(l.size(), 1);

  l.push_front(20);

  EXPECT_EQ(l.head()->data, 20);
  EXPECT_EQ(l.tail()->data, 10);
  EXPECT_EQ(l.size(), 2);
}

TEST(ClassDoublyLinkedList, can_push_back) {
  TDLL<int> l;
  l.push_back(10);

  EXPECT_EQ(l.head()->data, 10);
  EXPECT_EQ(l.tail()->data, 10);
  EXPECT_EQ(l.size(), 1U);

  l.push_back(20);

  EXPECT_EQ(l.head()->data, 10);
  EXPECT_EQ(l.tail()->data, 20);
  EXPECT_EQ(l.size(), 2);
}

TEST(ClassDoublyLinkedList, can_insert_by_index) {
  TDLL<int> l = {1, 3};
  TNode<int>* inserted = l.insert(2, 1);

  EXPECT_NE(inserted, nullptr);
  EXPECT_EQ(inserted->data, 2);
  EXPECT_EQ(l.size(), 3);

  l.insert(0, static_cast<size_t>(0));

  EXPECT_EQ(l.head()->data, 0);

  l.insert(4, l.size());

  EXPECT_EQ(l.tail()->data, 4);

  TDLL<int> expected = {0, 1, 2, 3, 4};

  EXPECT_EQ(l, expected);
}

TEST(ClassDoublyLinkedList, can_throw_when_insert_by_index_out_of_range) {
  TDLL<int> l = {1, 2};

  EXPECT_THROW(l.insert(10, 5), std::out_of_range);
}

TEST(ClassDoublyLinkedList, can_insert_by_node_pointer) {
  TDLL<int> l = {10, 20, 30};
  TNode<int>* mid_node = l.find(20);

  EXPECT_NE(mid_node, nullptr);

  TNode<int>* inserted = l.insert(25, mid_node);

  EXPECT_NE(inserted, nullptr);
  EXPECT_EQ(inserted->data, 25);
  EXPECT_EQ(l.size(), 4);

  TDLL<int> expected1 = {10, 20, 25, 30};

  EXPECT_EQ(l, expected1);

  TNode<int>* tail_node = l.tail();
  TNode<int>* new_tail = l.insert(40, tail_node);

  EXPECT_EQ(l.tail(), new_tail);
  EXPECT_EQ(l.tail()->data, 40);

  TDLL<int> expected2 = {10, 20, 25, 30, 40};

  EXPECT_EQ(l, expected2);
}

TEST(ClassDoublyLinkedList, can_throw_when_insert_by_wrong_node) {
  TDLL<int> l = {10, 20};
  TNode<int> foreign_node(100);

  EXPECT_THROW(l.insert(50, &foreign_node), std::logic_error);
  EXPECT_THROW(l.insert(50, nullptr), std::logic_error);
}

TEST(ClassDoublyLinkedList, can_pop_front) {
  TDLL<int> l = {1, 2, 3};

  EXPECT_EQ(l.pop_front(), 1);
  EXPECT_EQ(l.head()->data, 2);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.pop_front(), 2);
  EXPECT_EQ(l.pop_front(), 3);
  EXPECT_TRUE(l.is_empty());
  EXPECT_EQ(l.head(), nullptr);
  EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassDoublyLinkedList, can_pop_back) {
  TDLL<int> l = {1, 2, 3};

  EXPECT_EQ(l.pop_back(), 3);
  EXPECT_EQ(l.tail()->data, 2);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.pop_back(), 2);
  EXPECT_EQ(l.pop_back(), 1);
  EXPECT_TRUE(l.is_empty());
  EXPECT_EQ(l.head(), nullptr);
  EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassDoublyLinkedList, can_throw_when_pop_in_empty) {
  TDLL<int> l;

  EXPECT_THROW(l.pop_front(), std::underflow_error);
  EXPECT_THROW(l.pop_back(), std::underflow_error);
}

TEST(ClassDoublyLinkedList, can_erase_by_index) {
  TDLL<int> l = {10, 20, 30, 40};

  EXPECT_EQ(l.erase(1), 20);
  EXPECT_EQ(l.size(), 3);
  EXPECT_EQ(l.erase(0), 10);
  EXPECT_EQ(l.erase(l.size() - 1), 40);
  EXPECT_EQ(l.head()->data, 30);
  EXPECT_EQ(l.tail()->data, 30);
  EXPECT_EQ(l.size(), 1);
}

TEST(ClassDoublyLinkedList, can_throw_when_erase_out_of_range) {
  TDLL<int> l = {1, 2};

  EXPECT_THROW(l.erase(2), std::out_of_range);
}

TEST(ClassDoublyLinkedList, can_find_node) {
  TDLL<int> l = {10, 20, 30};
  TNode<int>* node = l.find(20);

  EXPECT_NE(node, nullptr);
  EXPECT_EQ(node->data, 20);

  TNode<int>* not_found = l.find(100);

  EXPECT_EQ(not_found, nullptr);
}

TEST(ClassDoublyLinkedList, can_compare_lists) {
  TDLL<int> l1 = {1, 2, 3};
  TDLL<int> l2 = {1, 2, 4};
  TDLL<int> l3 = {1, 2, 3};

  EXPECT_TRUE(l1 != l2);
  EXPECT_FALSE(l1 != l1);
  EXPECT_TRUE(l1 == l3);
}

TEST(ClassIteratorForDLL, can_use_begin_and_end) {
  TDLL<int> l = {10, 20, 30};
  TDLL<int>::iterator it1 = l.begin();
  TDLL<int>::iterator it2 = l.end();

  EXPECT_EQ(*it1, 10);
  EXPECT_EQ(l.tail()->data, 30);

  ++it1;
  ++it1;
  ++it1;

  EXPECT_TRUE(it1 == it2);
}

TEST(ClassIteratorForDLL, can_modify_elements_via_iterator) {
  TDLL<int> l = {1, 2, 3};
  TDLL<int>::iterator it = l.begin();
  *it = 10;

  EXPECT_EQ(l.head()->data, 10);
}

TEST(ClassIteratorForDLL, can_use_prefix_increment) {
  TDLL<int> l = {10, 20, 30};
  TDLL<int>::iterator it = l.begin();
  TDLL<int>::iterator ref = ++it;

  EXPECT_EQ(*it, 20);
  EXPECT_EQ(*ref, 20);
}

TEST(ClassIteratorForDLL, can_use_postfix_increment) {
  TDLL<int> l = {10, 20, 30};
  TDLL<int>::iterator it = l.begin();
  TDLL<int>::iterator old = it++;

  EXPECT_EQ(*old, 10);
  EXPECT_EQ(*it, 20);
}

TEST(ClassIteratorForDLL, can_use_prefix_decrement) {
  TDLL<int> l = {10, 20, 30};
  TDLL<int>::iterator it = l.begin();
  it += 2;
  TDLL<int>::iterator ref = --it;

  EXPECT_EQ(*it, 20);
  EXPECT_EQ(*ref, 20);
}

TEST(ClassIteratorForDLL, can_use_postfix_decrement) {
  TDLL<int> l = {10, 20, 30};
  TDLL<int>::iterator it = l.begin();
  it += 2;
  TDLL<int>::iterator old = it--;

  EXPECT_EQ(*old, 30);
  EXPECT_EQ(*it, 20);
}

TEST(ClassIteratorForDLL, can_use_addition_assignment_offset) {
  TDLL<int> l = {10, 20, 30, 40};
  TDLL<int>::iterator it = l.begin();
  it += 2;

  EXPECT_EQ(*it, 30);
}

TEST(ClassIteratorForDLL, can_use_subtraction_assignment_offset) {
  TDLL<int> l = {10, 20, 30, 40};
  TDLL<int>::iterator it = l.begin();
  it += 3;
  it -= 2;

  EXPECT_EQ(*it, 20);
}

TEST(ClassIteratorForDLL, can_use_addition_operator_offset) {
  TDLL<int> l = {10, 20, 30, 40};
  TDLL<int>::iterator offset_it = l.begin() + 3;

  EXPECT_EQ(*offset_it, 40);
}

TEST(ClassIteratorForDLL, can_use_subtraction_operator_offset) {
  TDLL<int> l = {10, 20, 30, 40};
  TDLL<int>::iterator it = l.begin() + 3;
  TDLL<int>::iterator offset_it = it - 2;

  EXPECT_EQ(*offset_it, 20);
}

TEST(ClassIteratorForDLL, can_compare_iterators) {
  TDLL<int> l = {10, 20};
  TDLL<int>::iterator it1 = l.begin();
  TDLL<int>::iterator it2 = l.begin();

  EXPECT_TRUE(it1 == it2);

  ++it2;

  EXPECT_TRUE(it1 != it2);
}

TEST(ClassIteratorForDLL, can_work_with_range_based_for) {
  TDLL<int> l = {1, 2, 3};
  int sum = 0;
  for (int val : l) {
    sum += val;
  }

  EXPECT_EQ(sum, 6);
}

TEST(ClassIteratorForDLL, can_use_const_iterator) {
  const TDLL<int> l = {100, 200};
  TDLL<int>::const_iterator it = l.cbegin();

  EXPECT_EQ(*it, 100);
  EXPECT_TRUE(it != l.cend());
}
