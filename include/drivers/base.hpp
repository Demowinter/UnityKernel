#pragma once
#include <libstd/vector.hpp>
#include <drivers/info.hpp>
#include <kernel/subsystems/driver/driver.hpp>
#include <kernel/subsystems/driver/cmd.hpp>
// #include

namespace Driver {
    class BaseDriver {
    public:
        BaseDriver(Category driCategory, Type driType) : driverInfo{driCategory, driType} {}
        virtual ~BaseDriver() = default;

        virtual bool initialize() = 0;
        virtual void finalize() = 0;

        virtual Kernel::DriverSubsystem::CommandStatus executeCommand(Kernel::DriverSubsystem::Command& command) {
            return Kernel::DriverSubsystem::CommandStatus::Unsupported;
        }

        Info info() const { return driverInfo; }

    protected:
        Info driverInfo;

        Kernel::DriverSubsystem::DriverID driver;
    };
}