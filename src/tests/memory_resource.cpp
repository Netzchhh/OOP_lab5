#include "memory_resource.hpp"
#include <new>  // for std::align_val_t

memory_resource::memory_resource() {}

memory_resource::~memory_resource() {
    for (auto& pr : allocated_) {
        operator delete(pr.first, std::align_val_t(pr.second.second));
    }
}

void* memory_resource::do_allocate(size_t bytes, size_t alignment) {
    void* p = operator new(bytes, std::align_val_t(alignment));
    allocated_[p] = {bytes, alignment};
    return p;
}

void memory_resource::do_deallocate(void* p, size_t bytes, size_t alignment) {
    auto it = allocated_.find(p);
    if (it != allocated_.end() && it->second.first == bytes && it->second.second == alignment) {
        operator delete(p, std::align_val_t(alignment));
        allocated_.erase(it);
    }
    // Ignore invalid deallocates for simplicity; in production, consider throwing an exception
}

bool memory_resource::do_is_equal(const std::pmr::memory_resource& other) const noexcept{
    return this == &other;
}
