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

    STDLib::Vector<ResourceID> listBlockDevice();

    bool resizeBlockDevice(ResourceID id, std::size_t sectors);

    std::optional<std::size_t> readBlockDevice(ResourceID id,  void* dest, std::size_t lba, std::size_t sectors);
    std::optional<std::size_t> writeBlockDevice(ResourceID id, const void* src, std::size_t lba, std::size_t sectors);
}