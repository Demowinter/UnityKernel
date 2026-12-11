#include <array>
#include <atomic>
#include <string_view>
#include <exception>
#include <cstddef>
#include <cstdint>
#include <libenv/memory.hpp>
#include <libenv/system.hpp>
#include <librt/runtime.hpp>

using ConstructorFunc = void(*)();
using ExitFunc = void(*)(void*);

struct ExitEntry {
    ExitFunc func;
    void* param;
    
    void* dso;

    ExitEntry* next;
    ExitEntry* prev;
};

constexpr std::size_t maxGuards = 128;

[[maybe_unused]] static std::atomic_flag guardListLock;
[[maybe_unused]] static std::array<std::uint64_t*, maxGuards> guardKeys;
[[maybe_unused]] static std::array<std::atomic_int8_t, maxGuards> guardLocks;

static ExitEntry* exitListEnd = nullptr;

// C++ symbols
extern "C" {
    extern ConstructorFunc __init_array_start[];
    extern ConstructorFunc __init_array_end[];
}

// C++ ABI
extern "C" {
    int __cxa_guard_acquire(std::int64_t* guardObject) {
        // while (guardListLock.test_and_set(std::memory_order_acquire));

        // lock(mutex)

        if (*guardObject) return 0;

        return 1;
    }

    void __cxa_guard_release(std::int64_t* guardObject) {
        *guardObject = 1;
        
        // unlock(mutex)
    }

    void __cxa_guard_abort(std::int64_t* guardObject) {
        CXXRuntime::abort("__cxa_guard_abort()", "error while constructing the object");
    }

    int __cxa_atexit(ExitFunc func, void* param, void* dso) {
        ExitEntry* entry = new ExitEntry;

        if (!entry) return 1;

        *entry = {func, param, dso};

        if (!exitListEnd) exitListEnd = entry;

        else {
            entry->prev = exitListEnd;
            exitListEnd->next = entry;

            exitListEnd = entry;
        }

        return 0;
    }

    void __cxa_finalize(void* dso) {
        for (auto entry = exitListEnd; entry != nullptr; entry = entry->prev)
                if (!dso || entry->dso == dso) entry->func(entry->param);
    }
}

// C API
extern "C" {
    void abort() {
        CXXRuntime::abort("::abort()", "abnormal program termination");
    }
}

// C++ API
namespace std {
    void terminate() noexcept {
        CXXRuntime::abort("std::terminate()", "unrecoverable C++ runtime failure");
    }
}

// C++ memory API
void* operator new(std::size_t size) {
    void* ptr = ENV::Memory::allocate(size);

    if (!ptr) CXXRuntime::abort("operator new()", "allocation error");

    return ptr;
}

void* operator new[](std::size_t size) {
    void* ptr = ENV::Memory::allocate(size);

    if (!ptr) CXXRuntime::abort("operator new[]()", "allocation error");

    return ptr;
}

void operator delete(void* ptr) {
    ENV::Memory::deallocate(ptr);
}

void operator delete(void* ptr, std::size_t) {
    ENV::Memory::deallocate(ptr);
}

void operator delete[](void* ptr) {
    ENV::Memory::deallocate(ptr);
}

void operator delete[](void* ptr, std::size_t) {
    ENV::Memory::deallocate(ptr);
}

// Kernel Runtime API
namespace CXXRuntime {
    void initialize() {
        for (auto ctor = __init_array_start; ctor != __init_array_end; ctor++) (*ctor)();
    }
    
    void finalize() {
        __cxa_finalize(nullptr);
    }

    void abort(std::string_view what) noexcept {
        abort("CXXRuntime::abort()", what);
    }

    void abort(std::string_view who, std::string_view what) noexcept {
        static bool aborted = false;

        if (!aborted) {
            aborted = true;
            
            finalize();
        }

        ENV::System::panic(who, what);
    }
}