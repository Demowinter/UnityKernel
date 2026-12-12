#include <algorithm>
#include <drivers/info.hpp>
#include <drivers/blockdev/ramdisk.hpp>
#include <kernel/subsystems/driver/cmd.hpp>
#include <kernel/subsystems/block/block.hpp>
#include <kernel/subsystems/block/mgmt.hpp>
#include <kernel/subsystems/block/cmd.hpp>

namespace Driver::Blockdev {
    RamdiskDriver::RamdiskDriver() : BaseDriver{Category::Blk, Type::RamDisk} {}

    bool RamdiskDriver::initialize() { return true; }

    void RamdiskDriver::finalize() {
        for (auto [devid, device] : devices) Kernel::BlockSubsystem::removeBlockDevice(devid);
    }

    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::executeCommand(Kernel::DriverSubsystem::Command& command) {
        auto cmd = static_cast<Kernel::BlockSubsystem::Command>(command.command);
        

        switch (cmd) {
            case Kernel::BlockSubsystem::Command::CreateDevice: return createDevice(command);
            case Kernel::BlockSubsystem::Command::RemoveDevice: return removeDevice(command);
            case Kernel::BlockSubsystem::Command::ResizeDevice: return resizeDevice(command);
            case Kernel::BlockSubsystem::Command::ReadDevice: return readDevice(command);
            case Kernel::BlockSubsystem::Command::WriteDevice: return writeDevice(command);
            case Kernel::BlockSubsystem::Command::GetDeviceInfo: return getDeviceInfo(command);
            default: return Kernel::DriverSubsystem::CommandStatus::Unsupported;
        }
    }

    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::createDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::DeviceID)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto& devid = *static_cast<Kernel::BlockSubsystem::DeviceID*>(command.payload);

        devid = Kernel::BlockSubsystem::addBlockDevice(selfid);

        if (devid == Kernel::BlockSubsystem::invalidID) return Kernel::DriverSubsystem::CommandStatus::Fail;

        devices.insert(devid, RamdiskDevice{});

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }

    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::removeDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::DeviceID)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto devid = *static_cast<Kernel::BlockSubsystem::DeviceID*>(command.payload);

        if (!devices.find(devid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        devices.erase(devid);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
    
    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::resizeDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::ResizeRequest)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto req = static_cast<Kernel::BlockSubsystem::ResizeRequest*>(command.payload);

        if (!devices.find(req->devid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        devices.at(req->devid).storage.resize(req->sectors * sectorSize);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
    
    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::readDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::IORequest)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto req = static_cast<Kernel::BlockSubsystem::IORequest*>(command.payload);

        if (!devices.find(req->devid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        RamdiskDevice& device = devices.at(req->devid);

        req->sectors = std::min(req->sectors, device.storage.size());

        auto it = device.storage.begin() + req->lba * sectorSize;

        std::copy(it, it + req->sectors * sectorSize, req->buffer);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
    
    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::writeDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::IORequest)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto req = static_cast<Kernel::BlockSubsystem::IORequest*>(command.payload);

        if (!devices.find(req->devid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        RamdiskDevice& device = devices.at(req->devid);

        req->sectors = std::min(req->sectors, device.storage.size());

        auto it = device.storage.begin() + req->lba * sectorSize;

        std::copy(req->buffer, req->buffer + req->sectors * sectorSize, it);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }

    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::getDeviceInfo(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::DeviceInfo)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto info = static_cast<Kernel::BlockSubsystem::DeviceInfo*>(command.payload);

        if (!devices.find(info->devid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        info->logicalSectorSize = sectorSize;
        info->logicalSectorSize = sectorSize;
        info->sectorCount = devices.at(info->devid).storage.size() / sectorSize;

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
}