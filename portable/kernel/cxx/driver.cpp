#include <algorithm>
#include <optional>
#include <cstdint>
#include <libstd/vector.hpp>
#include <libstd/map.hpp>
#include <libstd/idreg.hpp>
#include <drivers/info.hpp>
#include <drivers/base.hpp>
#include <drivers/loadlist.hpp>
#include <kernel/subsystems/driver/driver.hpp>
#include <kernel/subsystems/driver/cmd.hpp>

namespace Kernel::DriverSubsystem {
    struct DriverEntry {
        bool loaded = false;

        Driver::BaseDriver* instance = nullptr;
    };


    static STDLib::IDRegistry<DriverID, invalidID> registry;
    static STDLib::Map<DriverID, DriverEntry> drivers;

    constexpr uint8_t excludeNoneFlag = 0x01;
    constexpr uint8_t excludeLoadedFlag = 0x02;
    constexpr uint8_t excludeUnloadedFlag = 0x04;


    STDLib::Vector<DriverID> findDrivers(Driver::Category category, Driver::Type type, uint8_t excludeFlag) {
        STDLib::Vector<DriverID> drilist;

        for (const auto& [id, driver] : drivers) {
            Driver::Info driinfo = driver.instance->getInfo();
            
            bool category_ok = driinfo.category == category || category == Driver::Category::Any;
            bool type_ok = driinfo.type == type || type == Driver::Type::Any;
            bool exclude_ok = excludeFlag & excludeNoneFlag || (excludeFlag & excludeLoadedFlag && !driver.loaded)  || (excludeFlag & excludeUnloadedFlag && driver.loaded);

            if (category_ok && type_ok && exclude_ok) drilist.push_back(id);
        }

        return drilist;
    }

    //----------------------API----------------------

    void initialize() {
        for (const auto& driver : Driver::loadDriverList()) {
            DriverID id = registry.allocate();

            if (id == invalidID) break;

            driver->setDriverID(id);
            drivers.insert(id, DriverEntry{false, driver});
        }
    }

    void finalize() {
        for (auto& [id, driver] : drivers) drivers.at(id).instance->finalize();
        for (auto& [id, driver] : drivers) delete driver.instance;

        drivers.clear();
    }

    bool loadDriver(DriverID id) {
        if (!isDriverExists(id)) return false;
        if (isDriverLoaded(id)) return true;

        auto& driver = drivers.at(id);

        if (driver.instance->initialize()) {
            driver.loaded = true;

            return true;
        }

        driver.instance->finalize();
        
        return false;
    }

    void unloadDriver(DriverID id) {
        if (!isDriverExists(id) || !isDriverLoaded(id)) return;

        auto& driver = drivers.at(id);

        driver.instance->finalize();
        driver.loaded = false;
    }

    STDLib::Vector<DriverID> getDrivers(Driver::Category category, Driver::Type type) {
        return findDrivers(category, type, excludeNoneFlag);
    }

    STDLib::Vector<DriverID> getLoadedDrivers(Driver::Category category, Driver::Type type) {
        return findDrivers(category, type, excludeUnloadedFlag);
    }

    bool isDriverExists(DriverID id) {
        return id != invalidID && drivers.find(id);
    }

    bool isDriverLoaded(DriverID id) {
        if (!isDriverExists(id)) return false;

        return drivers.at(id).loaded;
    }

    std::optional<Driver::Info> getDriverInfo(DriverID id) {
        if (!isDriverExists(id)) return std::nullopt;

        return drivers.at(id).instance->getInfo();
    }
    
    //----------------------API----------------------

    //------------------Command-API------------------

    CommandStatus executeCommand(DriverID id, Command& command) {
        if (!isDriverLoaded(id)) return CommandStatus::Fail;

        return drivers.at(id).instance->executeCommand(command);
    }

    CommandStatus executeCommand(DriverID id, std::uint32_t command, void* payload, std::size_t size) {
        Command cmd{};
        cmd.command = command;
        cmd.payloadSize = size;
        cmd.payload = payload;

        return executeCommand(id, cmd);
    }

    //------------------Command-API------------------
}