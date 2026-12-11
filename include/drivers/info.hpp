#pragma once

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
}