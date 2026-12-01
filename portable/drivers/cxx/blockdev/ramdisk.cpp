#include <algorithm>
#include <libbase/memory.hpp>
#include <drivers/blockdev/ramdisk.hpp>
#include <kernel/subsystems/block/block.hpp>

namespace Driver::Blockdev {
    RamdiskDriver::RamdiskDriver() : BlockdevDriver{Type::RamDisk} {}

    bool RamdiskDriver::initialize() {
        // Kernel::BlockSubsystem::registerDriver(this);

        return true;
    }

    void RamdiskDriver::finalize() {
        // for (auto it = resources.begin(); it != resources.end(); it++) Kernel::ResourceSubsystem::unregisterResource(it.key());
    }

    bool RamdiskDriver::resize(BlockDeviceID blkid, uint32_t sectors) {
        devices.at(blkid) = STDLib::Vector<uint8_t>(0, static_cast<size_t>(sectors) * sectorSize);

        return true;
    }

    bool RamdiskDriver::read(BlockDeviceID blkid, uint32_t lba, void* buffer, uint32_t count) const {
        if (!devices.at(blkid).size() || !buffer) return false;
        if (lba > sectors(blkid) || count > sectors(blkid) - lba) return false;

        auto it = devices.at(blkid).begin() + lba * sectorSize;

        uint8_t* bytebuf = static_cast<uint8_t*>(buffer);

        std::copy(it, it + count * sectorSize, bytebuf);

        // memcpy(buffer, storage + lba * sectorSize, count * sectorSize);

        return true;
    }

    bool RamdiskDriver::write(BlockDeviceID blkid, uint32_t lba, const void* buffer, uint32_t count) {
        if (!devices.at(blkid).size() || !buffer) return false;
        if (lba > sectors(blkid) || count > sectors(blkid) - lba) return false;

        auto it = devices.at(blkid).begin() + lba * sectorSize;

        const uint8_t* bytebuf = static_cast<const uint8_t*>(buffer);

        std::copy(bytebuf, bytebuf + count * sectorSize, it);

        // memcpy(storage + lba * sectorSize, buffer, count * sectorSize);

        return true;
    }

    uint32_t RamdiskDriver::sectors(BlockDeviceID blkid) const {
        return devices.at(blkid).size() / sectorSize;
    }
}
