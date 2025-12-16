#ifndef MEMORY_RESOURCE_HPP
#define MEMORY_RESOURCE_HPP

#include <memory_resource>
#include <map>

class memory_resource : public std::pmr::memory_resource {
private:
    std::map<void*, std::pair<size_t, size_t>> allocated_;  // pointer -> (bytes, alignment)

public:
    memory_resource();
    ~memory_resource() override;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};

#endif
