#pragma once
#include <cstddef>
#include <cstdint>

namespace Kernel::PCISubsystem {
    enum class PCIClass {
        Unclassified            = 0x00,
        MassStorageController   = 0x01,
        NetworkController       = 0x02,
        DisplayController       = 0x04
    };

    enum class PCISubclass {

    };

    struct Device {
        uint32_t bus;
        uint32_t device;
        uint32_t function;
    };
}