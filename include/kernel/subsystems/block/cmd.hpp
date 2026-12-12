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
        DeviceID devid;
        std::size_t sectors;
    };

    struct IORequest {
        DeviceID devid;
        std::size_t lba;
        std::size_t sectors;
        std::uint8_t* buffer;
    };

    struct DeviceInfo {
        DeviceID devid;
        std::size_t logicalSectorSize;
        std::size_t physicalSectorSize;
        std::size_t sectorCount;
    };
}