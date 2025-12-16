#ifndef VECTOR_ITERATOR_HPP
#define VECTOR_ITERATOR_HPP

#include <iterator>

template <typename T>
class vector_iterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

private:
    pointer ptr_;

public:
    vector_iterator() : ptr_(nullptr) {}
    explicit vector_iterator(pointer p) : ptr_(p) {}

    reference operator*() const { return *ptr_; }
    pointer operator->() const { return ptr_; }

    vector_iterator& operator++() {
        ++ptr_;
        return *this;
    }

    vector_iterator operator++(int) {
        vector_iterator tmp(*this);
        ++ptr_;
        return tmp;
    }

    friend bool operator==(const vector_iterator& lhs, const vector_iterator& rhs) {
        return lhs.ptr_ == rhs.ptr_;
    }

    friend bool operator!=(const vector_iterator& lhs, const vector_iterator& rhs) {
        return lhs.ptr_ != rhs.ptr_;
    }
};

#endif
