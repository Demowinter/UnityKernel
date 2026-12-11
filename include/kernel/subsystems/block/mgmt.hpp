#pragma once
#include <kernel/subsystems/block/block.hpp>

namespace Kernel::BlockSubsystem {
    ResourceID addBlockDevice(DriverSubsystem::DriverID driver);
    void removeBlockDevice(ResourceID id);
}