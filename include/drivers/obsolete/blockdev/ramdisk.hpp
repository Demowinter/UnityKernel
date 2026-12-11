#pragma once
#include <cstdint>
#include <libstd/vector.hpp>
#include <libstd/map.hpp>
#include <drivers/blockdev.hpp>
#include <kernel/subsystems/block/block.hpp>

namespace Driver::Blockdev {
    struct RamdiskDevice {
        Kernel::BlockSubsystem::ResourceID resid;
        
        STDLib::Vector<std::uint8_t> storage;
    };

    class RamdiskDriver final : public BlockdevDriver {
    public:
        RamdiskDriver();    

        bool initialize() override;
        void finalize() override;

        BlockDeviceID createDevice() override;
        STDLib::Vector<BlockDeviceID> listDevices() override;

        bool resize(BlockDeviceID blkid, std::uint32_t sectors) override;

        bool read(BlockDeviceID blkid, std::uint32_t lba, void* buffer, std::uint32_t count = 1) const override;
        bool write(BlockDeviceID blkid, std::uint32_t lba, const void* buffer, std::uint32_t count = 1) override;

        std::uint32_t sectors(BlockDeviceID blkid) const override;

    private:
        STDLib::Map<BlockDeviceID, RamdiskDevice> devices;
    };
}
