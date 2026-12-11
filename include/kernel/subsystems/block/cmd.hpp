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
    };

    struct ResizeCommand {
        ResourceID resid;
        std::size_t size;
    };

    struct IOCommand {
        ResourceID resid;
        std::size_t lba;
        std::size_t size;
        std::uint8_t* buffer;
    };
}