#include <cstddef>
#include <cstdint>
#include <libbase/algo.hpp>
#include <liblltools/allocator.hpp>

namespace LLTools {
    FirstFitAllocator::FirstFitAllocator(std::uintptr_t heapStartAddr, std::uintptr_t heapEndAddr, std::size_t minBlockSize, std::size_t heapAlignment) : firstMemoryBlock{nullptr}, lastMemoryBlock{nullptr} {
        initialize(heapStartAddr, heapEndAddr, minBlockSize, heapAlignment);
    }

    bool FirstFitAllocator::initialize(std::uintptr_t heapStartAddr, std::uintptr_t heapEndAddr, std::size_t minBlockSize, std::size_t heapAlignment) {
        if (firstMemoryBlock || lastMemoryBlock) return false;

        this->minBlockSize = minBlockSize;
        this->heapAlignment = heapAlignment;

        std::uintptr_t heapDataAddr = initMemory(heapStartAddr, heapEndAddr);

        return heapDataAddr;
    }

    std::uint8_t* FirstFitAllocator::allocate(std::size_t size) {
        if (!firstMemoryBlock || !lastMemoryBlock) return nullptr;
        if (!size || size > usableHeapSize) return nullptr;

        for (auto mbh = firstMemoryBlock; mbh != nullptr; mbh = mbh->next) {
            if (mbh->flags & used) continue;

            if (mbh->size >= size + minBlockSize) {
                auto newBlock = split(mbh, size);

                if (newBlock) {
                    newBlock->flags |= used;

                    return getData(newBlock);
                }
            }

            if (mbh->size >= size) {
                mbh->flags |= used;

                return getData(mbh);
            } 
        }

        return nullptr;
    }

    MemoryBlockHeader* FirstFitAllocator::getFirstBlock() {
        return firstMemoryBlock;
    }

    MemoryBlockHeader* FirstFitAllocator::getLastBlock() {
        return lastMemoryBlock;
    }

    void FirstFitAllocator::deallocate(std::uint8_t* ptr) {
        if (!ptr || !firstMemoryBlock || !lastMemoryBlock) return;

        MemoryBlockHeader* mbh = getHeader(ptr);
        
        if (mbh->magic != memoryBlockMagic) return;
        if (!(mbh->flags & used)) return;

        mbh->flags &= ~used;

        if (mbh->next && !(mbh->next->flags & used)) merge(mbh, mbh->next);
        if (mbh->prev && !(mbh->prev->flags & used)) merge(mbh->prev, mbh);
    }

    MemoryBlockHeader* FirstFitAllocator::split(MemoryBlockHeader* mbh, std::size_t size) {
        if(!mbh) return nullptr;
        if (mbh->magic != memoryBlockMagic) return nullptr;
        if (mbh->flags & used || size > mbh->size) return nullptr;

        std::uintptr_t fullDataStartAddr = dataStart(mbh);
        std::uintptr_t fullDataEndAddr = dataEnd(mbh);

        std::uintptr_t secondDataAddr = alignAddress(fullDataStartAddr + size + sizeof(MemoryBlockHeader));
        std::uintptr_t secondHeaderAddr = secondDataAddr - sizeof(MemoryBlockHeader);

        if (secondDataAddr + minBlockSize >= fullDataEndAddr) return mbh;

        MemoryBlockHeader* firstBlock = mbh;
        MemoryBlockHeader* secondBlock = reinterpret_cast<MemoryBlockHeader*>(secondHeaderAddr);

        *secondBlock = *mbh;

        firstBlock->size = size;
        firstBlock->next = secondBlock;

        secondBlock->size = fullDataEndAddr - secondDataAddr;
        secondBlock->prev = firstBlock;

        if (secondBlock->next) secondBlock->next->prev = secondBlock;
        if (lastMemoryBlock == mbh) lastMemoryBlock = secondBlock;

        return firstBlock;
    }

    void FirstFitAllocator::merge(MemoryBlockHeader* mbh1, MemoryBlockHeader* mbh2) {
        if(!mbh1 || !mbh2) return;
        if (mbh1->magic != memoryBlockMagic || mbh2->magic != memoryBlockMagic) return;
        if (mbh1->next != mbh2 || mbh2->flags & used) return;

        mbh1->size = dataEnd(mbh2) - dataStart(mbh1);
        mbh1->next = mbh2->next;

        if (mbh2->next) mbh2->next->prev = mbh1;
        if (lastMemoryBlock == mbh2) lastMemoryBlock = mbh1;
    }

    std::uintptr_t FirstFitAllocator::alignAddress(std::uintptr_t addr) {
        return alignUp(addr, heapAlignment);
    }

    std::uintptr_t FirstFitAllocator::dataStart(MemoryBlockHeader* mbh) {
        if(!mbh) return 0;

        return (mbh->magic == memoryBlockMagic) ? reinterpret_cast<std::uintptr_t>(mbh) + sizeof(MemoryBlockHeader) : 0;
    }

    std::uintptr_t FirstFitAllocator::dataEnd(MemoryBlockHeader* mbh) {
        if(!mbh) return 0;

        return (mbh->magic == memoryBlockMagic) ? dataStart(mbh) + mbh->size : 0;
    }

    std::uintptr_t FirstFitAllocator::initMemory(std::uintptr_t heapStartAddr, std::uintptr_t heapEndAddr) {
        std::uintptr_t dataAddr = alignAddress(heapStartAddr + sizeof(MemoryBlockHeader));
        std::uintptr_t headerAddr = dataAddr - sizeof(MemoryBlockHeader);

        usableHeapSize = heapEndAddr - dataAddr;

        if (dataAddr + minBlockSize >= heapEndAddr) return 0;

        MemoryBlockHeader* mbh = reinterpret_cast<MemoryBlockHeader*>(headerAddr);
        mbh->magic = memoryBlockMagic;
        mbh->size = usableHeapSize;
        mbh->flags = 0;
        mbh->prev = nullptr;
        mbh->next = nullptr;

        firstMemoryBlock = mbh;
        lastMemoryBlock = mbh;

        return dataAddr;
    }

    std::uint8_t* FirstFitAllocator::getData(MemoryBlockHeader* mbh) {
        return reinterpret_cast<std::uint8_t*>(dataStart(mbh));
    }

    MemoryBlockHeader* FirstFitAllocator::getHeader(std::uint8_t* ptr) {
        return reinterpret_cast<MemoryBlockHeader*>(ptr - sizeof(MemoryBlockHeader));
    }
}