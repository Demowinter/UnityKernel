#pragma once
#include <limits>
#include <optional>
#include <cstddef>
#include <libstd/vector.hpp>
#include <drivers/info.hpp>

namespace Kernel::BlockSubsystem {
    using ResourceID = std::size_t;

    constexpr ResourceID invalidID = std::numeric_limits<ResourceID>::max();

    void initialize();
    void finalize();

    STDLib::Vector<ResourceID> getDevices();

    std::optional<std::size_t> getDeviceSectors(ResourceID id);
    std::optional<std::size_t> getDeviceSectorSize(ResourceID id);

    bool resizeDevice(ResourceID id, std::size_t sectors);

    std::optional<std::size_t> readDevice(ResourceID id,  void* dest, std::size_t lba, std::size_t sectors);
    std::optional<std::size_t> writeDevice(ResourceID id, const void* src, std::size_t lba, std::size_t sectors);
}