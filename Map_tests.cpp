#include "Map.hpp"
#include "unit_test_framework.hpp"
#include <string>
#include <vector>

using namespace std;

TEST(test_empty_map) {
  Map<string, int> m;
  ASSERT_TRUE(m.empty());
  ASSERT_EQUAL(m.size(), 0u);
  ASSERT_TRUE(m.begin() == m.end());
  ASSERT_TRUE(m.find("a") == m.end());
}

TEST(test_insert) {
  Map<string, int> m;
  auto r = m.insert({"a", 1});
  ASSERT_TRUE(r.second);
  ASSERT_EQUAL(r.first->first, "a");
  ASSERT_EQUAL(r.first->second, 1);
  ASSERT_EQUAL(m.size(), 1u);
  ASSERT_FALSE(m.empty());
}

TEST(test_insert_duplicate_key) {
  Map<string, int> m;
  m.insert({"a", 1});
  auto r = m.insert({"a", 99});
  ASSERT_FALSE(r.second);
  ASSERT_EQUAL(r.first->second, 1);   // original value kept
  ASSERT_EQUAL(m.size(), 1u);
}

TEST(test_find) {
  Map<string, int> m;
  m.insert({"b", 2});
  m.insert({"a", 1});
  m.insert({"c", 3});
  auto it = m.find("a");
  ASSERT_TRUE(it != m.end());
  ASSERT_EQUAL(it->second, 1);
  ASSERT_TRUE(m.find("zzz") == m.end());
  ASSERT_TRUE(m.find("") == m.end());
}

TEST(test_find_modify_value) {
  Map<string, int> m;
  m.insert({"a", 1});
  m.find("a")->second = 42;
  ASSERT_EQUAL(m["a"], 42);
}

TEST(test_subscript_creates_default) {
  Map<string, int> m;
  ASSERT_EQUAL(m["x"], 0);
  ASSERT_EQUAL(m.size(), 1u);
  Map<string, string> s;
  ASSERT_EQUAL(s["x"], "");
  ASSERT_EQUAL(s.size(), 1u);
}

TEST(test_subscript_assign_and_read) {
  Map<string, int> m;
  m["a"] = 5;
  m["a"] += 2;
  ASSERT_EQUAL(m["a"], 7);
  ASSERT_EQUAL(m.size(), 1u);
}

TEST(test_subscript_existing_not_overwritten) {
  Map<string, int> m;
  m.insert({"a", 3});
  ASSERT_EQUAL(m["a"], 3);
  ASSERT_EQUAL(m.size(), 1u);
}

TEST(test_iteration_sorted_by_key) {
  Map<string, int> m;
  m["pear"] = 3;
  m["apple"] = 1;
  m["zebra"] = 9;
  m["mango"] = 5;
  vector<string> keys;
  vector<int> vals;
  for (auto &p : m) {
    keys.push_back(p.first);
    vals.push_back(p.second);
  }
  ASSERT_EQUAL(keys, (vector<string>{"apple", "mango", "pear", "zebra"}));
  ASSERT_EQUAL(vals, (vector<int>{1, 5, 3, 9}));
}

TEST(test_copy_constructor_independent) {
  Map<string, int> a;
  a["x"] = 1;
  a["y"] = 2;
  Map<string, int> b(a);
  ASSERT_EQUAL(b.size(), 2u);
  b["x"] = 100;
  b["z"] = 3;
  ASSERT_EQUAL(a["x"], 1);
  ASSERT_EQUAL(a.size(), 2u);
  ASSERT_TRUE(a.find("z") == a.end());
}

TEST(test_assignment_independent) {
  Map<string, int> a;
  a["x"] = 1;
  Map<string, int> b;
  b["q"] = 7;
  b = a;
  ASSERT_EQUAL(b.size(), 1u);
  ASSERT_TRUE(b.find("q") == b.end());
  b["x"] = 50;
  ASSERT_EQUAL(a["x"], 1);
}

TEST(test_self_assignment) {
  Map<string, int> a;
  a["x"] = 1;
  Map<string, int> &ref = a;
  a = ref;
  ASSERT_EQUAL(a.size(), 1u);
  ASSERT_EQUAL(a["x"], 1);
}

TEST(test_custom_comparator) {
  Map<int, string, greater<int>> m;
  m[1] = "one";
  m[3] = "three";
  m[2] = "two";
  vector<int> keys;
  for (auto &p : m) keys.push_back(p.first);
  ASSERT_EQUAL(keys, (vector<int>{3, 2, 1}));
}

TEST(test_word_count) {
  Map<string, int> counts;
  for (string w : {"a", "b", "a", "c", "a", "b"}) ++counts[w];
  ASSERT_EQUAL(counts["a"], 3);
  ASSERT_EQUAL(counts["b"], 2);
  ASSERT_EQUAL(counts["c"], 1);
  ASSERT_EQUAL(counts.size(), 3u);
}

TEST_MAIN()
