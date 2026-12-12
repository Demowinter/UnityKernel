#pragma once
#include <kernel/subsystems/block/block.hpp>

namespace Kernel::BlockSubsystem {
    DeviceID addBlockDevice(DriverSubsystem::DriverID drvid);
    void removeBlockDevice(DeviceID devid);
}