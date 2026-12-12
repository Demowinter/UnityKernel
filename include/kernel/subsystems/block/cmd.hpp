#pragma once
#include <cstdint>
#include <kernel/subsystems/block/block.hpp>

namespace Kernel::BlockSubsystem {
    enum class Command : std::uint32_t {
        CreateDevice,
        RemoveDevice,
        ResizeDevice,
        ReadDevice,
        WriteDevice,
        GetDeviceInfo
    };

    struct ResizeRequest {
        ResourceID resid;
        std::size_t sectors;
    };

    struct IORequest {
        ResourceID resid;
        std::size_t lba;
        std::size_t sectors;
        std::uint8_t* buffer;
    };

    struct DeviceInfo {
        ResourceID resid;
        std::size_t logicalSectorSize;
        std::size_t physicalSectorSize;
        std::size_t sectorCount;
    };
}