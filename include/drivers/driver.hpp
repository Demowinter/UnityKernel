#pragma once
#include <libstd/vector.hpp>

namespace Driver {
    enum class Category {
        Any,
        Dev,    // Device driver category
        Blk,    // Blockdev driver category
        Fs      // Filesystem driver category
    };

    enum class Type {
        Any,
        RamDisk,
        Fat32,
        Ext4,
        AHCI,
        UHC
    };

    struct Info {
        Category category;
        Type type;
    };

    class BaseDriver {
    public:
        BaseDriver(Category driCategory, Type driType) : driverInfo{driCategory, driType} {}
        virtual ~BaseDriver() = default;

        virtual bool initialize() = 0;
        virtual void finalize() = 0;

        Info info() const { return driverInfo; }

    protected:
        Info driverInfo;
    };
}