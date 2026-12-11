#pragma once
#include <cstddef>
#include <cstdint>
#include <kernel/subsystems/driver/driver.hpp>

namespace Kernel::DriverSubsystem {
    enum class CommandStatus {
        Success,
        Fail,
        Unsupported
    };

    struct Command {
        std::uint32_t command;
        std::size_t payloadSize;
        
        void* payload;
    };

    CommandStatus executeCommand(DriverID id, Command& command);
    CommandStatus executeCommand(DriverID id, std::uint32_t command, void* payload, std::size_t size);

    template<typename Cmd = std::uint32_t>
    inline CommandStatus executeCommand(DriverID id, Cmd command) {
        Command cmd{};
        cmd.command = static_cast<std::uint32_t>(command);
        cmd.payloadSize = 0;
        cmd.payload = nullptr;

        return executeCommand(id, cmd);
    }

    template<typename Payload, typename Cmd = std::uint32_t>
    inline CommandStatus executeCommand(DriverID id, Cmd command, Payload& payload) {
        Command cmd{};
        cmd.command = static_cast<std::uint32_t>(command);
        cmd.payloadSize = sizeof(Payload);
        cmd.payload = &payload;

        return executeCommand(id, cmd);
    }
}