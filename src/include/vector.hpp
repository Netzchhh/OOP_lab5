#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <memory_resource>
#include <cstddef>
#include <utility>
#include "vector_iterator.hpp"

template <typename T>
class vector {
public:
    using allocator_type = std::pmr::polymorphic_allocator<T>;
    using iterator = vector_iterator<T>;
    using const_iterator = vector_iterator<const T>;

private:
    allocator_type alloc_;
    T* data_;
    size_t size_;
    size_t capacity_;

public:
    explicit vector(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : alloc_(mr), data_(nullptr), size_(0), capacity_(0) {}

    ~vector() {
        clear();
        if (data_) {
            alloc_.deallocate(data_, capacity_);
        }
    }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            reserve(capacity_ ? capacity_ * 2 : 1);
        }
        alloc_.construct(data_ + size_, value);
        ++size_;
    }

    void push_back(T&& value) {
        if (size_ == capacity_) {
            reserve(capacity_ ? capacity_ * 2 : 1);
        }
        alloc_.construct(data_ + size_, std::move(value));
        ++size_;
    }

    template <class... Args>
    void emplace_back(Args&&... args) {
        if (size_ == capacity_) {
            reserve(capacity_ ? capacity_ * 2 : 1);
        }
        alloc_.construct(data_ + size_, std::forward<Args>(args)...);
        ++size_;
    }

    void pop_back() {
        if (size_ > 0) {
            --size_;
            alloc_.destroy(data_ + size_);
        }
    }

    void reserve(size_t new_capacity) {
        if (new_capacity > capacity_) {
            T* new_data = alloc_.allocate(new_capacity);
            size_t i = 0;
            try {
                for (; i < size_; ++i) {
                    alloc_.construct(new_data + i, std::move(data_[i]));
                }
            } catch (...) {
                for (size_t j = 0; j < i; ++j) {
                    alloc_.destroy(new_data + j);
                }
                alloc_.deallocate(new_data, new_capacity);
                throw;
            }
            for (i = 0; i < size_; ++i) {
                alloc_.destroy(data_ + i);
            }
            if (data_) {
                alloc_.deallocate(data_, capacity_);
            }
            data_ = new_data;
            capacity_ = new_capacity;
        }
    }

    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            alloc_.destroy(data_ + i);
        }
        size_ = 0;
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    iterator begin() { return iterator(data_); }
    iterator end() { return iterator(data_ + size_); }
    const_iterator begin() const { return const_iterator(data_); }
    const_iterator end() const { return const_iterator(data_ + size_); }
};

#endif
