#include <libarch/arch.hpp>
#include <libarch/cpu.hpp>
#include <libarch/timer.hpp>
#include <libarch/interrupt.hpp>
#include <libplatform/platform.hpp>
#include <libplatform/pci.hpp>
#include <librt/runtime.hpp>
#include <libstd/string.hpp>
#include <libacpi/acpi.hpp>
// #include <drivers/ahci/ahci.hpp>
#include <unityboot/protocol.hpp>
#include <kernel/heap.hpp>
#include <kernel/subsystems/driver/driver.hpp>
#include <kernel/console.hpp>
#include <kernel/shell.hpp>
// #include <kernel/filesystem.hpp>

namespace Kernel {
    extern "C" [[noreturn]] void kernelMain(const UnityBootProtocol::BootInfo& info) {
        Console::clear();

        Console::info("Starting kernel32...");

        Heap::initialize(info.heapStart, info.heapEnd);
        CXXRuntime::initialize();

        Arch::initialize();
        Platform::initialize(info.platform);
        Platform::PCI::initialize();
        DriverSubsystem::initialize();

        // auto ahci = static_cast<Driver::AHCI::AHCIDriver*>(
        //     DriverSubsystem::loadDriver(Driver::Category::BLK, Driver::Type::AHCI));
        // if (ahci != nullptr) {
        //     Console::ok("AHCI SATA disk initialized");
        //     Console::info("AHCI port: ", false);
        //     Console::println(STDLib::hex(ahci->portNumber()));
        //     Console::info("Sectors: ", false);
        //     Console::println(STDLib::hex(ahci->sectors(0)));
        // } else {
        //     Console::warn("AHCI disk unavailable: ", false);
        //     Console::println(Driver::AHCI::lastInitializationError());
        // }

        Console::warn("Filesystem initialization is temporarily disabled!");
        Console::warn("The drivers are temporarily not working due to changes in the driver API!");

        // if (Filesystem::initialize()) Console::ok("Mounted ext4 ram disk");
        // else Console::warn("Could not initialize the default ext4 filesystem");

        if (ACPI::initialize(info.acpiRsdp, info.acpiRsdpSize)) Console::ok("ACPI tables initialized");
        else Console::warn("ACPI tables unavailable or invalid");

        // ACPI::SystemDescriptionTable

        Console::info("Memory region:");
        Console::info("        start: ", false);
        Console::println(STDLib::hex(info.heapStart));
        Console::info("          end: ", false);
        Console::println(STDLib::hex(info.heapEnd));

        Console::newline();

        Console::info("CPU manufacturer: ", false);
        Console::println(Arch::CPU::manufacturer(), 0x05);

        Console::newline();

        Console::print("Welcome to ");
        Console::println("UnityKernel! v0.1.0-alpha", 5);
        Console::newline();
        Console::println("Starting shell...");
        Console::newline();

        Arch::Timer::sleep(2000);

        // Start the interactive shell
        Shell::run(info.cmdline);

        DriverSubsystem::finalize();
        CXXRuntime::finalize();

        Arch::Interrupt::disable();
        Arch::CPU::halt();
    }
}
