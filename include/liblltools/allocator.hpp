#pragma once
#include <type_traits>
#include <cstddef>
#include <cstdint>

namespace LLTools {
    constexpr std::uint64_t memoryBlockMagic = 0xF5CD3EE914E9D29F;

    constexpr std::uint8_t used = 0x01;
    constexpr std::uint8_t reserved1 = 0x02;
    constexpr std::uint8_t reserved2 = 0x04;

    struct MemoryBlockHeader {
        std::uint64_t magic;

        std::size_t size;
        std::uint8_t flags;

        MemoryBlockHeader* next;
        MemoryBlockHeader* prev;
    };

    class FirstFitAllocator {
    public:
        FirstFitAllocator() = default;
        FirstFitAllocator(std::uintptr_t heapStartAddr, std::uintptr_t heapEndAddr, std::size_t minBlockSize = 32, std::size_t heapAlignment = 16);

        bool initialize(std::uintptr_t heapStartAddr, std::uintptr_t heapEndAddr, std::size_t minBlockSize = 32, std::size_t heapAlignment = 16);

        std::uint8_t* allocate(std::size_t size);
        void deallocate(std::uint8_t* ptr);

        MemoryBlockHeader* getFirstBlock();
        MemoryBlockHeader* getLastBlock();

    private:
        MemoryBlockHeader* split(MemoryBlockHeader* mbh, std::size_t size);
        void merge(MemoryBlockHeader* mbh1, MemoryBlockHeader* mbh2);

        std::uintptr_t alignAddress(std::uintptr_t addr);

        std::uintptr_t dataStart(MemoryBlockHeader* mbh);
        std::uintptr_t dataEnd(MemoryBlockHeader* mbh);

        std::uintptr_t initMemory(std::uintptr_t heapStartAddr, std::uintptr_t heapEndAddr);

        std::uint8_t* getData(MemoryBlockHeader* mbh);

        MemoryBlockHeader* getHeader(std::uint8_t* ptr);

        std::size_t usableHeapSize;
        std::size_t minBlockSize;
        std::size_t heapAlignment;

        MemoryBlockHeader* firstMemoryBlock;
        MemoryBlockHeader* lastMemoryBlock;
    };

    static_assert(std::is_trivially_constructible_v<MemoryBlockHeader>);
    static_assert(std::is_trivially_destructible_v<MemoryBlockHeader>);

    static_assert(std::is_trivially_constructible_v<FirstFitAllocator>);
    static_assert(std::is_trivially_destructible_v<FirstFitAllocator>);
}