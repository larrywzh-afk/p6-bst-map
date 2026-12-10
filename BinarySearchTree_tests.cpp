#include "BinarySearchTree.hpp"
#include "unit_test_framework.hpp"
#include <sstream>
#include <string>

using namespace std;

TEST(test_empty_tree) {
  BinarySearchTree<int> tree;
  ASSERT_TRUE(tree.empty());
  ASSERT_EQUAL(tree.size(), 0u);
  ASSERT_EQUAL(tree.height(), 0u);
  ASSERT_TRUE(tree.find(1) == tree.end());
  ASSERT_TRUE(tree.min_element() == tree.end());
  ASSERT_TRUE(tree.max_element() == tree.end());
  ASSERT_TRUE(tree.min_greater_than(1) == tree.end());
  ASSERT_TRUE(tree.check_sorting_invariant());
  ostringstream oss;
  tree.traverse_inorder(oss);
  tree.traverse_preorder(oss);
  ASSERT_EQUAL(oss.str(), "");
}

TEST(test_single_element) {
  BinarySearchTree<int> tree;
  tree.insert(5);
  ASSERT_FALSE(tree.empty());
  ASSERT_EQUAL(tree.size(), 1u);
  ASSERT_EQUAL(tree.height(), 1u);
  ASSERT_EQUAL(*tree.min_element(), 5);
  ASSERT_EQUAL(*tree.max_element(), 5);
  ASSERT_TRUE(tree.min_greater_than(5) == tree.end());
  ASSERT_EQUAL(*tree.min_greater_than(4), 5);
}

TEST(test_insert_find) {
  BinarySearchTree<int> tree;
  for (int x : {5, 3, 8, 1, 4, 7, 9}) {
    tree.insert(x);
  }
  ASSERT_EQUAL(tree.size(), 7u);
  ASSERT_EQUAL(tree.height(), 3u);
  for (int x : {1, 3, 4, 5, 7, 8, 9}) {
    ASSERT_TRUE(tree.find(x) != tree.end());
    ASSERT_EQUAL(*tree.find(x), x);
  }
  ASSERT_TRUE(tree.find(0) == tree.end());
  ASSERT_TRUE(tree.find(6) == tree.end());
  ASSERT_TRUE(tree.find(10) == tree.end());
  ASSERT_TRUE(tree.check_sorting_invariant());
}

TEST(test_min_max_min_greater) {
  BinarySearchTree<int> tree;
  for (int x : {5, 3, 8, 1, 4, 7, 9}) {
    tree.insert(x);
  }
  ASSERT_EQUAL(*tree.min_element(), 1);
  ASSERT_EQUAL(*tree.max_element(), 9);
  ASSERT_EQUAL(*tree.min_greater_than(0), 1);
  ASSERT_EQUAL(*tree.min_greater_than(1), 3);
  ASSERT_EQUAL(*tree.min_greater_than(4), 5);
  ASSERT_EQUAL(*tree.min_greater_than(5), 7);
  ASSERT_EQUAL(*tree.min_greater_than(6), 7);
  ASSERT_EQUAL(*tree.min_greater_than(8), 9);
  ASSERT_TRUE(tree.min_greater_than(9) == tree.end());
  ASSERT_TRUE(tree.min_greater_than(100) == tree.end());
}

TEST(test_degenerate_trees) {
  BinarySearchTree<int> right;
  for (int i = 1; i <= 5; ++i) right.insert(i);
  ASSERT_EQUAL(right.height(), 5u);
  ASSERT_TRUE(right.check_sorting_invariant());
  ASSERT_EQUAL(*right.min_element(), 1);
  ASSERT_EQUAL(*right.max_element(), 5);

  BinarySearchTree<int> left;
  for (int i = 5; i >= 1; --i) left.insert(i);
  ASSERT_EQUAL(left.height(), 5u);
  ASSERT_TRUE(left.check_sorting_invariant());
  ASSERT_EQUAL(*left.min_element(), 1);
  ASSERT_EQUAL(*left.max_element(), 5);
  ASSERT_EQUAL(*left.min_greater_than(2), 3);
}

TEST(test_traversals) {
  BinarySearchTree<int> tree;
  for (int x : {5, 3, 8, 1, 4, 7, 9}) {
    tree.insert(x);
  }
  ostringstream in, pre;
  tree.traverse_inorder(in);
  tree.traverse_preorder(pre);
  ASSERT_EQUAL(in.str(), "1 3 4 5 7 8 9 ");
  ASSERT_EQUAL(pre.str(), "5 3 1 4 8 7 9 ");
}

TEST(test_iterator_order) {
  BinarySearchTree<int> tree;
  for (int x : {5, 3, 8, 1, 4, 7, 9}) {
    tree.insert(x);
  }
  int expected = 0;
  int prev = 0;
  for (int x : tree) {
    ASSERT_TRUE(x > prev);
    prev = x;
    ++expected;
  }
  ASSERT_EQUAL(expected, 7);
}

TEST(test_copy_constructor) {
  BinarySearchTree<int> a;
  for (int x : {5, 3, 8}) a.insert(x);
  BinarySearchTree<int> b(a);
  ASSERT_EQUAL(b.size(), 3u);
  ASSERT_EQUAL(b.to_string(), a.to_string());
  // deep copy: changing b leaves a alone
  b.insert(1);
  ASSERT_EQUAL(a.size(), 3u);
  ASSERT_TRUE(a.find(1) == a.end());
  ASSERT_EQUAL(b.size(), 4u);
}

TEST(test_copy_empty) {
  BinarySearchTree<int> a;
  BinarySearchTree<int> b(a);
  ASSERT_TRUE(b.empty());
}

TEST(test_assignment) {
  BinarySearchTree<int> a;
  for (int x : {5, 3, 8}) a.insert(x);
  BinarySearchTree<int> b;
  b.insert(100);
  b = a;
  ASSERT_EQUAL(b.size(), 3u);
  ASSERT_TRUE(b.find(100) == b.end());
  ASSERT_EQUAL(b.to_string(), a.to_string());
  b.insert(1);
  ASSERT_TRUE(a.find(1) == a.end());
}

TEST(test_self_assignment) {
  BinarySearchTree<int> a;
  for (int x : {5, 3, 8}) a.insert(x);
  BinarySearchTree<int> &ref = a;
  a = ref;
  ASSERT_EQUAL(a.size(), 3u);
  ASSERT_TRUE(a.find(3) != a.end());
}

TEST(test_assign_to_empty_and_from_empty) {
  BinarySearchTree<int> a, b;
  a.insert(1);
  a = b;
  ASSERT_TRUE(a.empty());
  b = a;
  ASSERT_TRUE(b.empty());
}

TEST(test_custom_comparator) {
  BinarySearchTree<int, greater<int>> tree;
  for (int x : {5, 3, 8}) tree.insert(x);
  ASSERT_TRUE(tree.check_sorting_invariant());
  // with greater<>, "min" is the largest number
  ASSERT_EQUAL(*tree.min_element(), 8);
  ASSERT_EQUAL(*tree.max_element(), 3);
  ostringstream oss;
  tree.traverse_inorder(oss);
  ASSERT_EQUAL(oss.str(), "8 5 3 ");
}

TEST(test_strings) {
  BinarySearchTree<string> tree;
  for (string s : {"pear", "apple", "zebra"}) tree.insert(s);
  ASSERT_EQUAL(*tree.min_element(), "apple");
  ASSERT_EQUAL(*tree.max_element(), "zebra");
  ASSERT_EQUAL(*tree.min_greater_than("apple"), "pear");
}

TEST(test_broken_invariant) {
  // Modifying an element through an iterator can break the invariant.
  BinarySearchTree<int> tree;
  for (int x : {5, 3, 8, 1, 4}) tree.insert(x);
  *tree.find(1) = 6;      // 6 is in the left subtree of 5
  ASSERT_FALSE(tree.check_sorting_invariant());
}

TEST(test_invariant_deep_violation) {
  // Violation is two levels below the root, not at a direct child.
  BinarySearchTree<int> tree;
  for (int x : {10, 5, 15, 7}) tree.insert(x);
  ASSERT_TRUE(tree.check_sorting_invariant());
  *tree.find(7) = 12;     // 12 is in the left subtree of 10 via 5's right
  ASSERT_FALSE(tree.check_sorting_invariant());
}

TEST_MAIN()
