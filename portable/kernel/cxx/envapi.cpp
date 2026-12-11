#include <kernel/console.hpp>
#include <kernel/heap.hpp>
#include <kernel/system.hpp>
#include <libenv/tty.hpp>
#include <libenv/memory.hpp>
#include <libenv/system.hpp>

namespace ENV {
    namespace TTY {
        void clear() {
            Kernel::Console::clear();
        }

        void newline() {
            Kernel::Console::newline();
        }

        void write(std::byte byte, std::uint8_t color) {
            Kernel::Console::write(byte, color);
        }

        void write(const void* str, std::size_t size, std::uint8_t color) {
            Kernel::Console::write(str, size, color);
        }

        void print(std::string_view str, std::uint8_t color) {
            Kernel::Console::print(str, color);
        }
    
        void println(std::string_view str, std::uint8_t color) {
            Kernel::Console::println(str, color);
        }

        void ok(std::string_view str, bool newline) {
            Kernel::Console::ok(str, newline);
        }

        void info(std::string_view str, bool newline) {
            Kernel::Console::info(str, newline);
        }
        
        void warn(std::string_view str, bool newline) {
            Kernel::Console::warn(str, newline);
        }
        
        void fail(std::string_view str, bool newline) {
            Kernel::Console::fail(str, newline);
        }

        void onKeyPress(std::uint8_t scancode, bool shift, bool ctrl, bool alt) {
            Kernel::Console::onKeyPress(scancode, shift, ctrl, alt);
        }
    }

    namespace Memory {
        void* allocate(std::size_t size) {
            return Kernel::Heap::allocate(size);
        }

        void deallocate(void* ptr) {
            Kernel::Heap::deallocate(ptr);
        }
    }

    namespace System {
        void panic(std::string_view who, std::string_view what) {
            Kernel::System::panic(who, what);
        }
    }
}