// Copyright 2026 smvax

#include <gtest/gtest.h>
#include "../lib_disjoint_set_union/disjoint_set_union.h"

TEST(ClassDSU, can_create_with_normal_init_cons) {
  DSU dsu1(9);
  DSU dsu2(100);

  EXPECT_EQ(dsu1.get_size(), 9);
  EXPECT_EQ(dsu2.get_size(), 100);
}

TEST(ClassDSU, can_throw_init_cons_with_zero) {
  ASSERT_THROW(DSU dsu1(0), std::logic_error);
}

TEST(ClassDSU, can_find_easy) {
  DSU dsu1(100);

  EXPECT_EQ(dsu1.find(5), 5);
  EXPECT_EQ(dsu1.find(0), 0);
  EXPECT_EQ(dsu1.find(99), 99);
}

TEST(ClassDSU, can_joint_once) {
  DSU dsu1(100);
  dsu1.joint(42, 52);

  EXPECT_EQ(dsu1.find(51), 51);
  EXPECT_EQ(dsu1.find(41), 41);
  EXPECT_EQ(dsu1.find(42), 42);
  EXPECT_EQ(dsu1.find(52), 42);
  EXPECT_EQ(dsu1.find(53), 53);
}

TEST(ClassDSU, can_joint_many_and_find_hard) {
  DSU dsu1(100);
  dsu1.joint(42, 52);
  dsu1.joint(52, 67);
  dsu1.joint(67, 69);
  dsu1.joint(52, 55);

  EXPECT_EQ(dsu1.find(43), 43);
  EXPECT_EQ(dsu1.find(41), 41);
  EXPECT_EQ(dsu1.find(42), 42);
  EXPECT_EQ(dsu1.find(52), 42);
  EXPECT_EQ(dsu1.find(67), 42);
  EXPECT_EQ(dsu1.find(69), 42);
  EXPECT_EQ(dsu1.find(55), 42);
}

TEST(ClassDSU, can_compress_path_when_joint_many) {
  DSU dsu1(100);
  dsu1.joint(0, 1);
  dsu1.joint(1, 2);
  dsu1.joint(2, 3);
  dsu1.joint(3, 4);
  dsu1.joint(2, 4);

  EXPECT_EQ(dsu1.get_ranks()[0], 1);
  EXPECT_EQ(dsu1.get_ranks()[1], 0);
  EXPECT_EQ(dsu1.get_ranks()[2], 0);
  EXPECT_EQ(dsu1.get_ranks()[3], 0);
  EXPECT_EQ(dsu1.get_ranks()[4], 0);
  EXPECT_EQ(dsu1.get_ranks()[5], 0);
}
