#include <algorithm>
#include <libstd/vector.hpp>
#include <libstd/map.hpp>
#include <libstd/idreg.hpp>
#include <drivers/blockdev.hpp>
#include <kernel/subsystems/driver/driver.hpp>
#include <kernel/subsystems/block/block.hpp>
#include <kernel/subsystems/block/mgmt.hpp>
#include <kernel/subsystems/block/callback.hpp>

namespace Kernel::BlockSubsystem {
    struct BlockDeviceEntry {
        Driver::Blockdev::BlockDeviceID blkid;
        Driver::Blockdev::BlockdevDriver* instance;
    };

    static STDLib::IDRegistry<ResourceID, invalidID> registry;

    static STDLib::Map<ResourceID, BlockDeviceEntry> devices;
    static STDLib::Vector<Callback::CallbackHandler> onAddDevice;
    static STDLib::Vector<Callback::CallbackHandler> onRemoveDevice;

    static DriverSubsystem::DriverID ramdiskDriver = DriverSubsystem::invalidID;

    void initialize() {
        for (auto driver : DriverSubsystem::getDrivers(Driver::Category::Blk, Driver::Type::RamDisk)) {
            if (!DriverSubsystem::loadDriver(driver)) continue;

            ramdiskDriver = driver;

            break;
        }
    }

    void finalize() {
        if (ramdiskDriver != DriverSubsystem::invalidID) DriverSubsystem::unloadDriver(ramdiskDriver);
    }

    STDLib::Vector<ResourceID> listBlockDevice() {
        STDLib::Vector<ResourceID> list;

        for (const auto& [id, device] : devices) list.push_back(id);

        return list;
    }

    bool resizeBlockDevice(ResourceID id, std::size_t sectors) {
        BlockDeviceEntry& device = devices.at(id);
        
        return device.instance->resize(device.blkid, sectors);
    }

    std::size_t readBlockDevice(ResourceID id,  void* dest, std::size_t lba, std::size_t sectors) {
        BlockDeviceEntry& device = devices.at(id);

        return device.instance->read(device.blkid, lba, dest, sectors);
    }

    std::size_t writeBlockDevice(ResourceID id, const void* src, std::size_t lba, std::size_t sectors) {
        BlockDeviceEntry& device = devices.at(id);

        return device.instance->write(device.blkid, lba, src, sectors);
    }

    namespace Management {
        ResourceID addBlockDevice(Driver::Blockdev::BlockdevDriver* instance, Driver::Blockdev::BlockDeviceID id) {
            ResourceID resid = registry.allocate();

            devices.insert(resid, BlockDeviceEntry{id, instance});

            for (Callback::CallbackHandler handler : onAddDevice) handler(resid);

            return resid;
        }

        void removeBlockDevice(ResourceID id) {
            for (Callback::CallbackHandler handler : onRemoveDevice) handler(id);

            devices.erase(id);
            registry.free(id);
        }
    }

    namespace Callback {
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
}