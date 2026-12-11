#pragma once
#include <cstddef>

namespace ENV::Memory {
    void* allocate(std::size_t size);
    void deallocate(void* ptr);
}