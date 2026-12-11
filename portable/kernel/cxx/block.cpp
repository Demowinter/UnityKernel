#include <algorithm>
#include <optional>
#include <libstd/vector.hpp>
#include <libstd/map.hpp>
#include <libstd/idreg.hpp>
#include <kernel/subsystems/driver/driver.hpp>
#include <kernel/subsystems/driver/cmd.hpp>
#include <kernel/subsystems/block/block.hpp>
#include <kernel/subsystems/block/mgmt.hpp>
#include <kernel/subsystems/block/callback.hpp>
#include <kernel/subsystems/block/cmd.hpp>

namespace Kernel::BlockSubsystem {
    struct BlockDeviceEntry {
        DriverSubsystem::DriverID driver;
    };

    static STDLib::IDRegistry<ResourceID, invalidID> registry;
    static STDLib::Map<ResourceID, BlockDeviceEntry> devices;
    static STDLib::Vector<CallbackHandler> onAddDevice;
    static STDLib::Vector<CallbackHandler> onRemoveDevice;


    void initialize() {
        for (auto driver : DriverSubsystem::getDrivers(Driver::Category::Blk, Driver::Type::RamDisk)) {
            if (!DriverSubsystem::loadDriver(driver)) continue;

            DriverSubsystem::executeCommand(driver, Command::CreateDevice);

            break;
        }
    }

    void finalize() {
        for (auto [resid, device] : devices)
            DriverSubsystem::executeCommand(device.driver, Command::RemoveDevice, resid);
    }

    STDLib::Vector<ResourceID> listBlockDevice() {
        STDLib::Vector<ResourceID> list;

        for (const auto& [id, device] : devices) list.push_back(id);

        return list;
    }

    bool resizeBlockDevice(ResourceID id, std::size_t sectors) {
        BlockDeviceEntry& device = devices.at(id);

        ResizeCommand cmd{};
        cmd.resid = id;
        cmd.size = sectors;

        return DriverSubsystem::executeCommand(device.driver, Command::ResizeDevice, cmd) == DriverSubsystem::CommandStatus::Success;
    }

    std::optional<std::size_t> readBlockDevice(ResourceID id,  void* dest, std::size_t lba, std::size_t sectors) {
        BlockDeviceEntry& device = devices.at(id);

        IOCommand cmd{};
        cmd.resid = id;
        cmd.lba = lba;
        cmd.size = sectors;
        cmd.buffer = static_cast<uint8_t*>(dest);

        DriverSubsystem::CommandStatus status = DriverSubsystem::executeCommand(device.driver, Command::ReadDevice, cmd);

        if (status != DriverSubsystem::CommandStatus::Success) return std::nullopt;

        return cmd.size;
    }

    std::optional<std::size_t> writeBlockDevice(ResourceID id, const void* src, std::size_t lba, std::size_t sectors) {
        BlockDeviceEntry& device = devices.at(id);

        IOCommand cmd{};
        cmd.resid = id;
        cmd.lba = lba;
        cmd.size = sectors;
        cmd.buffer = static_cast<uint8_t*>(const_cast<void*>(src));

        DriverSubsystem::CommandStatus status = DriverSubsystem::executeCommand(device.driver, Command::WriteDevice, cmd);

        if (status != DriverSubsystem::CommandStatus::Success) return std::nullopt;

        return cmd.size;
    }

    ResourceID addBlockDevice(DriverSubsystem::DriverID driver) {
        ResourceID resid = registry.allocate();

        devices.insert(resid, BlockDeviceEntry{driver});

        for (CallbackHandler handler : onAddDevice) handler(resid);

        return resid;
    }

    void removeBlockDevice(ResourceID id) {
        for (CallbackHandler handler : onRemoveDevice) handler(id);

        devices.erase(id);
        registry.free(id);
    }

    void setCallback(CallbackHandler handler, CallbackType type) {
        switch (type) {
            case CallbackType::AddBlockDevice: {
                if (std::find(onAddDevice.begin(), onAddDevice.end(), handler) == onAddDevice.end()) onAddDevice.push_back(handler);

                break;
            }

            case CallbackType::RemoveBlockDevice: {
                if (std::find(onRemoveDevice.begin(), onRemoveDevice.end(), handler) == onRemoveDevice.end()) onRemoveDevice.push_back(handler);

                break;
            }
            
            default: break;
        }
    }

    void clearCallback(CallbackHandler handler, CallbackType type) {
        switch (type) {
            case CallbackType::AddBlockDevice: {
                auto it = std::find(onAddDevice.begin(), onAddDevice.end(), handler);

                if (it != onAddDevice.end()) onAddDevice.erase(it);

                break;
            }

            case CallbackType::RemoveBlockDevice: {
                auto it = std::find(onRemoveDevice.begin(), onRemoveDevice.end(), handler);

                if (it != onRemoveDevice.end()) onRemoveDevice.erase(it);

                break;
            }
            
            default: break;
        }
    }
}