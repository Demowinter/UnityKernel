#pragma once
#include <kernel/subsystems/block/block.hpp>

namespace Kernel::BlockSubsystem::Callback {
    using CallbackHandler = void(*)(ResourceID);

    enum class CallbackType {
        AddBlockDevice,
        RemoveBlockDevice
    };

    void setCallback(CallbackHandler handler, CallbackType type);
    void clearCallback(CallbackHandler handler, CallbackType type);
}