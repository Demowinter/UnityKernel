#include <algorithm>
#include <libbase/memory.hpp>
#include <drivers/blockdev/ramdisk.hpp>
// #include <kernel/subsystems/block/block.hpp>
#include <kernel/subsystems/block/mgmt.hpp>

namespace Driver::Blockdev {
    RamdiskDriver::RamdiskDriver() : BlockdevDriver{Type::RamDisk} {}

    bool RamdiskDriver::initialize() { return true; }

    void RamdiskDriver::finalize() {
        // for (auto it = resources.begin(); it != resources.end(); it++) Kernel::ResourceSubsystem::unregisterResource(it.key());
    }

    BlockDeviceID RamdiskDriver::createDevice() {
        BlockDeviceID blkid = registry.allocate();

        devices.insert(blkid, RamdiskDevice{Kernel::BlockSubsystem::addBlockDevice(this, blkid)});
    }

    STDLib::Vector<BlockDeviceID> RamdiskDriver::listDevices() {
        STDLib::Vector<BlockDeviceID> list;

        for (const auto& [blkid, entry] : devices) list.push_back(blkid);

        return list;
    }

    bool RamdiskDriver::resize(BlockDeviceID blkid, uint32_t sectors) {
        devices.at(blkid).storage = STDLib::Vector<uint8_t>(0, static_cast<size_t>(sectors) * sectorSize);

        return true;
    }

    bool RamdiskDriver::read(BlockDeviceID blkid, uint32_t lba, void* buffer, uint32_t count) const {
        if (!devices.at(blkid).storage.size() || !buffer) return false;
        if (lba > sectors(blkid) || count > sectors(blkid) - lba) return false;

        auto it = devices.at(blkid).storage.begin() + lba * sectorSize;

        uint8_t* bytebuf = static_cast<uint8_t*>(buffer);

        std::copy(it, it + count * sectorSize, bytebuf);

        // memcpy(buffer, storage + lba * sectorSize, count * sectorSize);

        return true;
    }

    bool RamdiskDriver::write(BlockDeviceID blkid, uint32_t lba, const void* buffer, uint32_t count) {
        if (!devices.at(blkid).storage.size() || !buffer) return false;
        if (lba > sectors(blkid) || count > sectors(blkid) - lba) return false;

        auto it = devices.at(blkid).storage.begin() + lba * sectorSize;

        const uint8_t* bytebuf = static_cast<const uint8_t*>(buffer);

        std::copy(bytebuf, bytebuf + count * sectorSize, it);

        // memcpy(storage + lba * sectorSize, buffer, count * sectorSize);

        return true;
    }

    uint32_t RamdiskDriver::sectors(BlockDeviceID blkid) const {
        return devices.at(blkid).storage.size() / sectorSize;
    }
}
