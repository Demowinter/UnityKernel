#pragma once
// #include <string_view>

namespace Platform {
    enum class FirmwareType {
        None,
        ROMFW,
        BIOS,
        UEFI
    };

    enum class BootloaderType {
        None,
        GRUB,
        UBoot,
        Limine,
        SystemDBoot
    };

    // Hardware Description Type
    enum class HDType {
        None,
        ACPI,
        DeviceTree,
        Firmware
    };

    struct Info {
        FirmwareType firmware;
        BootloaderType bootloader;
        HDType hdt;
    };

    bool initialize(const Info& info);

    bool hasUSB();

    // namespace APIC {
    //     void shutdown();
    //     void reboot();
    // }
}