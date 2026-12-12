#pragma once
#include <cstdint>
#include <libstd/vector.hpp>
#include <libstd/map.hpp>
#include <drivers/base.hpp>
#include <kernel/subsystems/driver/cmd.hpp>
#include <kernel/subsystems/block/block.hpp>
#include <kernel/subsystems/block/cmd.hpp>

namespace Driver::Blockdev {
    constexpr std::uint32_t sectorSize = 512;

    struct RamdiskDevice {
        STDLib::Vector<std::uint8_t> storage;
    };

    class RamdiskDriver final : public BaseDriver {
    public:
        RamdiskDriver();

        bool initialize() override;
        void finalize() override;

        Kernel::DriverSubsystem::CommandStatus executeCommand(Kernel::DriverSubsystem::Command& command) override;

    private:
        Kernel::DriverSubsystem::CommandStatus createDevice(Kernel::DriverSubsystem::Command& command);
        Kernel::DriverSubsystem::CommandStatus removeDevice(Kernel::DriverSubsystem::Command& command);
        Kernel::DriverSubsystem::CommandStatus resizeDevice(Kernel::DriverSubsystem::Command& command);
        Kernel::DriverSubsystem::CommandStatus readDevice(Kernel::DriverSubsystem::Command& command);
        Kernel::DriverSubsystem::CommandStatus writeDevice(Kernel::DriverSubsystem::Command& command);
        Kernel::DriverSubsystem::CommandStatus getDeviceInfo(Kernel::DriverSubsystem::Command& command);

        STDLib::Map<Kernel::BlockSubsystem::ResourceID, RamdiskDevice> devices;
    };
}