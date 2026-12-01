#pragma once
#include <drivers/blockdev.hpp>
#include <kernel/subsystems/block/block.hpp>

namespace Kernel::BlockSubsystem::Management {
    ResourceID addBlockDevice(Driver::Blockdev::BlockdevDriver* instance, Driver::Blockdev::BlockDeviceID id);
    void removeBlockDevice(ResourceID id);
}