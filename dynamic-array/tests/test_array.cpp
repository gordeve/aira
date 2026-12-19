#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <vector>

#include "array.h"

namespace {

struct TrackedObject {
  static inline int alive_count = 0;
  static inline int copy_count = 0;
  static inline int move_count = 0;

  int value = 0;

  explicit TrackedObject(int v = 0) : value(v) {
    ++alive_count;
  }

  TrackedObject(const TrackedObject& other) : value(other.value) {
    ++alive_count;
    ++copy_count;
  }

  TrackedObject(TrackedObject&& other) noexcept : value(other.value) {
    other.value = -1;
    ++alive_count;
    ++move_count;
  }

  TrackedObject& operator=(const TrackedObject& other) {
    if (this != &other) {
      value = other.value;
      ++copy_count;
    }
    return *this;
  }

  TrackedObject& operator=(TrackedObject&& other) noexcept {
    if (this != &other) {
      value = other.value;
      other.value = -1;
      ++move_count;
    }
    return *this;
  }

  ~TrackedObject() { --alive_count; }

  static void Reset() {
    alive_count = 0;
    copy_count = 0;
    move_count = 0;
  }
};

std::vector<int> ToValues(const Array<TrackedObject>& arr) {
  std::vector<int> values;
  values.reserve(static_cast<size_t>(arr.size()));

  for (int i = 0; i < arr.size(); ++i) {
    values.push_back(arr[i].value);
  }

  return values;
}

class TrackedArrayTest : public ::testing::Test {
 protected:
  void SetUp() override {
    TrackedObject::Reset();
  }
  void TearDown() override {
    EXPECT_EQ(TrackedObject::alive_count, 0);
  }
};

}  // namespace

TEST_F(TrackedArrayTest, DefaultAndExplicitConstructors) {
  Array<TrackedObject> default_arr;
  EXPECT_EQ(default_arr.size(), 0);

  Array<TrackedObject> custom_arr(16);
  EXPECT_EQ(custom_arr.size(), 0);

  Array<TrackedObject> zero_arr(0);
  EXPECT_EQ(zero_arr.size(), 0);
  EXPECT_EQ(zero_arr.insert(TrackedObject(1)), 0);
  EXPECT_EQ(zero_arr.size(), 1);
  EXPECT_EQ(zero_arr[0].value, 1);
}

TEST_F(TrackedArrayTest, CopyAndMoveConstructors) {
  TrackedObject::copy_count = 0;
  TrackedObject::move_count = 0;
  Array<TrackedObject> source(3);
  source.insert(TrackedObject(10));
  source.insert(TrackedObject(20));
  source.insert(TrackedObject(30));

  Array<TrackedObject> copied(source);
  EXPECT_EQ(TrackedObject::copy_count, 6);
  EXPECT_EQ(TrackedObject::move_count, 0);
  EXPECT_EQ(ToValues(copied), (std::vector<int>{10, 20, 30}));
  EXPECT_EQ(ToValues(source), (std::vector<int>{10, 20, 30}));

  copied[1] = TrackedObject(99);
  EXPECT_EQ(source[1].value, 20);
  EXPECT_EQ(copied[1].value, 99);

  Array<TrackedObject> moved(std::move(source));
  EXPECT_EQ(TrackedObject::copy_count, 6);
  EXPECT_EQ(TrackedObject::move_count, 4);
  EXPECT_EQ(source.size(), 0);
  EXPECT_EQ(ToValues(moved), (std::vector<int>{10, 20, 30}));
}

TEST_F(TrackedArrayTest, CopyAndMoveAssignment) {
  TrackedObject::copy_count = 0;
  TrackedObject::move_count = 0;
  Array<TrackedObject> source(3);
  source.insert(TrackedObject(3));
  source.insert(TrackedObject(6));
  source.insert(TrackedObject(9));

  Array<TrackedObject> target(1);
  target.insert(TrackedObject(100));

  target = source;
  EXPECT_EQ(TrackedObject::copy_count, 7);
  EXPECT_EQ(TrackedObject::move_count, 0);
  EXPECT_EQ(ToValues(target), (std::vector<int>{3, 6, 9}));

  target = target;
  EXPECT_EQ(TrackedObject::copy_count, 7);
  EXPECT_EQ(TrackedObject::move_count, 0);
  EXPECT_EQ(ToValues(target), (std::vector<int>{3, 6, 9}));

  Array<TrackedObject> move_target(1);
  move_target.insert(TrackedObject(200));

  move_target = std::move(target);
  EXPECT_EQ(TrackedObject::copy_count, 8);
  EXPECT_EQ(TrackedObject::move_count, 3);
  EXPECT_EQ(target.size(), 0);
  EXPECT_EQ(ToValues(move_target), (std::vector<int>{3, 6, 9}));

  move_target = std::move(move_target);
  EXPECT_EQ(ToValues(move_target), (std::vector<int>{3, 6, 9}));
}

TEST_F(TrackedArrayTest, InsertAppendAndGrowUsesMoves) {
  TrackedObject::copy_count = 0;
  TrackedObject::move_count = 0;
  Array<TrackedObject> arr(9);

  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(arr.insert(TrackedObject(i * 2)), i);
  }
  EXPECT_EQ(ToValues(arr), (std::vector<int>{0, 2, 4, 6, 8, 10, 12, 14, 16, 18}));
  EXPECT_EQ(TrackedObject::move_count, 9);
  EXPECT_EQ(TrackedObject::copy_count, 10);
}

TEST_F(TrackedArrayTest, InsertAtIndexShiftsWithMoves) {
  TrackedObject::copy_count = 0;
  TrackedObject::move_count = 0;
  Array<TrackedObject> arr(2);
  arr.insert(TrackedObject(20));
  arr.insert(TrackedObject(40));

  EXPECT_EQ(arr.insert(0, TrackedObject(10)), 0);
  EXPECT_EQ(arr.insert(2, TrackedObject(30)), 2);
  EXPECT_GT(TrackedObject::move_count, 0);
  EXPECT_EQ(TrackedObject::copy_count, 4);
  EXPECT_EQ(ToValues(arr), (std::vector<int>{10, 20, 30, 40}));
}

TEST_F(TrackedArrayTest, RemoveElementsShiftsAndDestroys) {
  TrackedObject::copy_count = 0;
  TrackedObject::move_count = 0;
  Array<TrackedObject> arr;
  for (int i = 1; i <= 5; ++i) {
    arr.insert(TrackedObject(i * 10));
  }
  const int alive_before = TrackedObject::alive_count;

  arr.remove(2);

  EXPECT_EQ(TrackedObject::alive_count, alive_before - 1);
  EXPECT_EQ(TrackedObject::move_count, 2);
  EXPECT_EQ(ToValues(arr), (std::vector<int>{10, 20, 40, 50}));

  arr.remove(0);
  arr.remove(arr.size() - 1);
  EXPECT_EQ(ToValues(arr), (std::vector<int>{20, 40}));
}

TEST_F(TrackedArrayTest, SubscriptAndSize) {
  Array<TrackedObject> arr;
  EXPECT_EQ(arr.size(), 0);

  arr.insert(TrackedObject(11));
  arr.insert(TrackedObject(22));
  arr[0].value = 110;
  arr[1] = TrackedObject(220);

  const Array<TrackedObject>& const_arr = arr;
  EXPECT_EQ(const_arr.size(), 2);
  EXPECT_EQ(const_arr[0].value, 110);
  EXPECT_EQ(const_arr[1].value, 220);
}

TEST_F(TrackedArrayTest, ForwardAndReverseIterators) {
  Array<TrackedObject> empty;
  EXPECT_FALSE(empty.iterator().hasNext());
  EXPECT_FALSE(empty.reverseIterator().hasNext());

  Array<TrackedObject> arr;
  for (int i = 1; i <= 4; ++i) {
    arr.insert(TrackedObject(i));
  }

  for (auto it = arr.iterator();; it.next()) {
    it.set(TrackedObject(it.get().value * 10));
    if (!it.hasNext()) {
      break;
    }
  }

  const Array<TrackedObject>& const_arr = arr;
  std::vector<int> forward;
  for (auto it = const_arr.iterator();; it.next()) {
    forward.push_back(it.get().value);
    if (!it.hasNext()) {
      break;
    }
  }
  EXPECT_EQ(forward, (std::vector<int>{10, 20, 30, 40}));

  std::vector<int> reverse;
  for (auto it = const_arr.reverseIterator();; it.next()) {
    reverse.push_back(it.get().value);
    if (!it.hasNext()) {
      break;
    }
  }
  EXPECT_EQ(reverse, (std::vector<int>{40, 30, 20, 10}));
}

TEST_F(TrackedArrayTest, StringTest) {
  Array<std::string> a(1);
  for (int i = 0; i < 10; ++i) {
    a.insert(std::string(100, static_cast<char>('A' + i)));
  }

  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(a[i], std::string(100, static_cast<char>('A' + i)));
  }
}
