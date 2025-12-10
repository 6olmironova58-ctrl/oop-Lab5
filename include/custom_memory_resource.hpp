#ifndef CUSTOM_MEMORY_RESOURCE_HPP
#define CUSTOM_MEMORY_RESOURCE_HPP

#include <memory_resource>
#include <map>
#include <iostream>
#include <cstdlib>
#include <stdexcept>

class CustomMemoryResource : public std::pmr::memory_resource {
private:
    std::map<void*, size_t> used_blocks;
    std::map<size_t, std::vector<void*>> free_blocks;

    void* find_reusable_block(size_t bytes) {
        auto it = free_blocks.lower_bound(bytes);
        if (it != free_blocks.end() && !it->second.empty()) {
            void* ptr = it->second.back();
            it->second.pop_back();
            if (it->second.empty()) free_blocks.erase(it);
            return ptr;
        }
        return nullptr;
    }

public:
    CustomMemoryResource() = default;

    CustomMemoryResource(const CustomMemoryResource&) = delete;
    CustomMemoryResource& operator=(const CustomMemoryResource&) = delete;

    void* do_allocate(size_t bytes, size_t alignment) override {
        if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
            std::cout << "Выравнивание должно быть степенью двойки" << '\n';
            throw std::bad_alloc();
        }

        if (bytes == 0) bytes = 1;

        if (bytes % alignment != 0) {
            std::cout << "Количество байтов должно нацело делится на выравниивание" << '\n';
            throw std::bad_alloc();
        }

        void* reused = find_reusable_block(bytes);
        if (reused) {
            used_blocks[reused] = bytes;
            return reused;
        }

        void* ptr =  std::aligned_alloc(alignment, bytes);
        if (!ptr) throw std::bad_alloc();

        used_blocks[ptr] = bytes;
        return ptr;
    }

    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override {
        if (!ptr) return;

        auto it = used_blocks.find(ptr);
        if (it != used_blocks.end()) {
            free_blocks[it->second].push_back(ptr);
            used_blocks.erase(it);
        } else 
            throw std::logic_error("Попытка освобождения не выделенной памяти");
    }

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

    ~CustomMemoryResource() {
        for (auto& [ptr, size] : used_blocks)
            std::free(ptr);

        for (auto& [size, ptrs] : free_blocks)
            for (void* ptr : ptrs) 
                std::free(ptr);
    }
};

#endif