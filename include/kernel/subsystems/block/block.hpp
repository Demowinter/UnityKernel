#pragma once
#include <limits>
#include <optional>
#include <cstddef>
#include <libstd/vector.hpp>
#include <drivers/info.hpp>

namespace Kernel::BlockSubsystem {
    using DeviceID = std::size_t;

    constexpr DeviceID invalidID = std::numeric_limits<DeviceID>::max();

    void initialize();
    void finalize();

    STDLib::Vector<DeviceID> getDevices();

    std::optional<std::size_t> getDeviceSectors(DeviceID id);
    std::optional<std::size_t> getDeviceSectorSize(DeviceID id);

    bool resizeDevice(DeviceID id, std::size_t sectors);

    std::optional<std::size_t> readDevice(DeviceID id,  void* dest, std::size_t lba, std::size_t sectors);
    std::optional<std::size_t> writeDevice(DeviceID id, const void* src, std::size_t lba, std::size_t sectors);
}