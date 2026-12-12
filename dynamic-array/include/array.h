#ifndef DYNAMICARRAY_INCLUDE_ARRAY_H_
#define DYNAMICARRAY_INCLUDE_ARRAY_H_

#include <cassert>
#include <cstdlib>
#include <iterator>
#include <memory>
#include <new>
#include <utility>

template <typename T>
class Array final {
private:
  static constexpr size_t kDefaultCapacity = 8;

  T* data_;
  size_t capacity_;
  size_t size_;

  Array(Array&& other, size_t new_capacity) : Array(new_capacity) {
    try {
      size_t count = std::min(other.size_, new_capacity);
      for (size_t i = 0; i < count; ++i) {
        new (data_ + i) T(std::move_if_noexcept(other.data_[i]));
      }
      size_ = count;
      for (size_t i = 1; i <= other.size_; ++i) {
        other.data_[other.size_ - i].~T();
      }
      other.size_ = 0;
    } catch (...) {
      for (size_t i = 1; i <= size_; ++i) {
        data_[size_ - i].~T();
      }
      std::free(data_);
      throw;
    }
  }

  Array(const Array& other, size_t new_capacity) : Array(new_capacity) {
    try {
      size_t count = std::min(other.size_, new_capacity);
      std::uninitialized_copy(other.data_, other.data_ + count, data_);
      size_ = count;
    } catch (...) {
      std::free(data_);
      throw;
    }
  }

  void swap(Array& other) noexcept {
    std::swap(this->data_, other.data_);
    std::swap(this->capacity_, other.capacity_);
    std::swap(this->size_, other.size_);
  }

  template <typename Q, typename ArrayPtr>
  class IteratorAbstract;

  using Iterator = IteratorAbstract<T, Array*>;
  using ConstIterator = IteratorAbstract<const T, const Array*>;

public:
  Array() : Array(kDefaultCapacity) {}

  explicit Array(int capacity)
      : data_(nullptr), capacity_(0), size_(0) {
    assert(capacity >= 0);
    if (capacity > 0) {
      data_ = static_cast<T*>(
        std::malloc(sizeof(T) * static_cast<size_t>(capacity))
      );
      if (data_ == nullptr) {
        throw std::bad_alloc();
      }
      capacity_ = static_cast<size_t>(capacity);
    }
  }

  Array(const Array& other) : Array(other, static_cast<int>(other.capacity_)) {}

  Array(Array&& other) : Array(std::move(other), static_cast<int>(other.capacity_)) {}

  Array& operator=(const Array& other) {
    if (this != &other) {
      Array tmp(other);
      swap(tmp);
    }
    return *this;
  }

  Array& operator=(Array&& other) {
    if (this != &other) {
      Array tmp(std::move(other));
      swap(tmp);
    }
    return *this;
  }

  ~Array() {
    for (size_t i = 1; i <= size_; ++i) {
      data_[size_ - i].~T();
    }
    std::free(data_);
  }

  int insert(const T& value) {
    if (size_ == capacity_) {
      size_t next_cap = (capacity_ == 0) ? kDefaultCapacity : capacity_ * 2;
      Array tmp(std::move(*this), static_cast<int>(next_cap));
      swap(tmp);
      return insert(value);
    }
    new (data_ + size_) T(value);
    return static_cast<int>(size_++);
  }

  int insert(int index, const T& value) {
    assert(index >= 0 && static_cast<size_t>(index) <= size_);
    size_t pos = static_cast<size_t>(index);
    insert(value);
    for (size_t i = size_ - 1; i > pos; --i) {
      std::swap((*this)[static_cast<int>(i)], (*this)[static_cast<int>(i - 1)]);
    }
    return index;
  }

  void remove(int index) {
    assert(index >= 0 && static_cast<size_t>(index) < size_);
    size_t pos = static_cast<size_t>(index);
    for (size_t i = pos; i + 1 < size_; ++i) {
      (*this)[static_cast<int>(i)] = std::move_if_noexcept((*this)[static_cast<int>(i + 1)]);
    }
    --size_;
    data_[size_].~T();
  }

  const T& operator[](int index) const {
    assert(index >= 0 && static_cast<size_t>(index) < size_);
    return data_[index];
  }

  T& operator[](int index) {
    assert(index >= 0 && static_cast<size_t>(index) < size_);
    return data_[index];
  }

  int size() const {
    return static_cast<int>(size_);
  }

  Iterator iterator() {
    return Iterator(this, 0, false);
  }

  ConstIterator iterator() const {
    return ConstIterator(this, 0, false);
  }

  Iterator begin() {
    return iterator();
  }

  Iterator end() {
    return Iterator(this, size_, false);
  }

  Iterator reverseIterator() {
    return Iterator(this, (size_ > 0) ? size_ - 1 : 0, true);
  }

  ConstIterator reverseIterator() const {
    return ConstIterator(this, (size_ > 0) ? size_ - 1 : 0, true);
  }

private:
  template <typename Q, typename ArrayPtr>
  class IteratorAbstract {
  private:
    friend class Array;

    ArrayPtr array_ = nullptr;
    size_t index_ = 0;
    bool is_reverse_ = false;

    IteratorAbstract(ArrayPtr array, size_t index, bool is_reverse) noexcept
        : array_(array), index_(index), is_reverse_(is_reverse) {}

  public:
    IteratorAbstract() noexcept = default;
    IteratorAbstract(const IteratorAbstract& other) noexcept = default;
    IteratorAbstract& operator=(const IteratorAbstract& other) noexcept = default;

    const Q& get() const {
      assert(array_ != nullptr && index_ < static_cast<size_t>(array_->size()));
      return (*array_)[static_cast<int>(index_)];
    }

    void set(const Q& value) {
      assert(array_ != nullptr && index_ < static_cast<size_t>(array_->size()));
      (*array_)[static_cast<int>(index_)] = value;
    }

    void next() {
      assert(array_ != nullptr);
      if (is_reverse_) {
        if (index_ > 0) {
          --index_;
        } else {
          index_ = static_cast<size_t>(array_->size());
        }
      } else {
        ++index_;
      }
    }

    bool hasNext() const {
      if (array_ == nullptr || array_->size() == 0) {
        return false;
      }
      if (is_reverse_) {
        return index_ > 0;
      }
      return index_ + 1 < static_cast<size_t>(array_->size());
    }

    IteratorAbstract& operator+=(size_t n) noexcept {
      if (is_reverse_) {
        index_ = (n <= index_) ? (index_ - n) : 0;
      } else {
        index_ += n;
      }
      return *this;
    }

    friend IteratorAbstract operator+(const IteratorAbstract& a, size_t n) noexcept {
      IteratorAbstract copy(a);
      copy += n;
      return copy;
    }
  };
};

#endif  // DYNAMICARRAY_INCLUDE_ARRAY_H_