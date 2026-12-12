#pragma once
#include <optional>
#include <limits>
#include <cstddef>
#include <libstd/vector.hpp>
#include <drivers/info.hpp>

namespace Kernel::DriverSubsystem {
    using DriverID = std::size_t;

    constexpr DriverID invalidID = std::numeric_limits<DriverID>::max();

    void initialize();
    void finalize();

    bool loadDriver(DriverID id);
    void unloadDriver(DriverID id);

    STDLib::Vector<DriverID> getDrivers(Driver::Category category = Driver::Category::Any, Driver::Type type = Driver::Type::Any);
    STDLib::Vector<DriverID> getLoadedDrivers(Driver::Category category = Driver::Category::Any, Driver::Type type = Driver::Type::Any);

    bool isDriverExists(DriverID id);
    bool isDriverLoaded(DriverID id);

    std::optional<Driver::Info> getDriverInfo(DriverID id);
}