#pragma once
#include <memory_resource>
#include <vector>
#include <cstddef>
#include <algorithm>

class fixed_buffer : public std::pmr::memory_resource {
private:
    struct block_info {
        void* ptr;
        size_t size;
        bool is_free;
        
        block_info(void* p, size_t s, bool free = false) 
            : ptr(p), size(s), is_free(free) {}
    };

    char* buffer_;
    size_t buffer_size_;
    size_t used_;
    std::vector<block_info> blocks_;

public:
    fixed_buffer(size_t buffer_size) 
        : buffer_size_(buffer_size), used_(0) {
        buffer_ = new char[buffer_size_];
    }

    ~fixed_buffer() override {
        bool all_free = std::all_of(blocks_.begin(), blocks_.end(),
            [](const block_info& info) { return info.is_free; });
        
        if (!all_free) {
            blocks_.clear();
        }
        
        delete[] buffer_;
    }

    fixed_buffer(const fixed_buffer&) = delete;
    fixed_buffer& operator=(const fixed_buffer&) = delete;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override {
        for (auto& block : blocks_) {
            if (block.is_free && block.size >= bytes) {
                block.is_free = false;
                return block.ptr;
            }
        }

        if (used_ + bytes > buffer_size_) {
            throw std::bad_alloc();
        }

        void* ptr = buffer_ + used_;
        used_ += bytes;
        blocks_.emplace_back(ptr, bytes, false);
        return ptr;
    }

    void do_deallocate(void* p, size_t bytes, size_t alignment) override {
        auto it = std::find_if(blocks_.begin(), blocks_.end(),
            [p](const block_info& info) { return info.ptr == p; });
        
        if (it != blocks_.end()) {
            it->is_free = true;
        }
    }

    bool do_is_equal(const memory_resource& other) const noexcept override {
        return this == &other;
    }
};

template<typename T, typename Alloc, typename... Args>
T* allocator_new_object(Alloc& alloc, Args&&... args) {
    T* ptr = alloc.allocate(1);
    try {
        std::allocator_traits<Alloc>::construct(alloc, ptr, std::forward<Args>(args)...);
    } catch (...) {
        alloc.deallocate(ptr, 1);
        throw;
    }
    return ptr;
}

template<typename T, typename Alloc>
void allocator_delete_object(Alloc& alloc, T* ptr) {
    std::allocator_traits<Alloc>::destroy(alloc, ptr);
    alloc.deallocate(ptr, 1);
}