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
        for (auto [resid, device] : devices) Kernel::BlockSubsystem::removeBlockDevice(resid);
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
        if (command.payloadSize > 0) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        devices.insert(Kernel::BlockSubsystem::addBlockDevice(selfid), RamdiskDevice{});

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }

    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::removeDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::ResourceID)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto resid = *static_cast<Kernel::BlockSubsystem::ResourceID*>(command.payload);

        if (!devices.find(resid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        devices.erase(resid);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
    
    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::resizeDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::ResizeRequest)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto req = static_cast<Kernel::BlockSubsystem::ResizeRequest*>(command.payload);

        if (!devices.find(req->resid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        devices.at(req->resid).storage.resize(req->sectors * sectorSize);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
    
    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::readDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::IORequest)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto req = static_cast<Kernel::BlockSubsystem::IORequest*>(command.payload);

        if (!devices.find(req->resid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        RamdiskDevice& device = devices.at(req->resid);

        req->sectors = std::min(req->sectors, device.storage.size());

        auto it = device.storage.begin() + req->lba * sectorSize;

        std::copy(it, it + req->sectors * sectorSize, req->buffer);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
    
    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::writeDevice(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::IORequest)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto req = static_cast<Kernel::BlockSubsystem::IORequest*>(command.payload);

        if (!devices.find(req->resid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        RamdiskDevice& device = devices.at(req->resid);

        req->sectors = std::min(req->sectors, device.storage.size());

        auto it = device.storage.begin() + req->lba * sectorSize;

        std::copy(req->buffer, req->buffer + req->sectors * sectorSize, it);

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }

    Kernel::DriverSubsystem::CommandStatus RamdiskDriver::getDeviceInfo(Kernel::DriverSubsystem::Command& command) {
        if (command.payloadSize != sizeof(Kernel::BlockSubsystem::DeviceInfo)) return Kernel::DriverSubsystem::CommandStatus::Unsupported;

        auto info = static_cast<Kernel::BlockSubsystem::DeviceInfo*>(command.payload);

        if (!devices.find(info->resid)) return Kernel::DriverSubsystem::CommandStatus::Fail;

        info->logicalSectorSize = sectorSize;
        info->logicalSectorSize = sectorSize;
        info->sectorCount = devices.at(info->resid).storage.size() / sectorSize;

        return Kernel::DriverSubsystem::CommandStatus::Success;
    }
}