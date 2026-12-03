#include "weapons.hpp"

#include <cstdint>
#include "../process.hpp"
#include "../util.hpp"

namespace Trainer {
	namespace Weapons {
        const uint8_t INF_AMMO_INST_SIZE = 3;
        const uintptr_t INF_AMMO_TOTAL_LOCATION = 0x007428e6;
        const uint8_t INF_AMMO_TOTAL_ORIGINAL[] = { 0xff, 0x4e, 0xc };

        const uintptr_t INF_AMMO_MAG_LOCATION = 0x007428b0;
        const uint8_t INF_AMMO_MAG_ORIGINAL[] = { 0x89, 0x46, 0x8 };

        bool enableInfiniteAmmo(pid_t pid) {
            auto currentTotalBytes = getBytes(pid, INF_AMMO_TOTAL_LOCATION, INF_AMMO_INST_SIZE);
            auto currentMagBytes = getBytes(pid, INF_AMMO_MAG_LOCATION, INF_AMMO_INST_SIZE);
            if (currentTotalBytes.has_value() && areEqual(currentTotalBytes.value(), INF_AMMO_TOTAL_ORIGINAL)
            || currentMagBytes.has_value() && areEqual(currentMagBytes.value(), INF_AMMO_TOTAL_ORIGINAL)) {
                fillBytes(pid, INF_AMMO_TOTAL_LOCATION, 0x90, INF_AMMO_INST_SIZE);
                fillBytes(pid, INF_AMMO_MAG_LOCATION, 0x90, INF_AMMO_INST_SIZE);
                return true;
            }
            return false;
        }

        bool disableInfiniteAmmo(pid_t pid) {
            auto currentTotalBytes = getBytes(pid, INF_AMMO_TOTAL_LOCATION, INF_AMMO_INST_SIZE);
            auto currentMagBytes = getBytes(pid, INF_AMMO_MAG_LOCATION, INF_AMMO_INST_SIZE);
            if (currentTotalBytes.has_value() && isFilledWith<uint8_t>(currentTotalBytes.value(), 0x90)
            || currentMagBytes.has_value() && isFilledWith<uint8_t>(currentMagBytes.value(), 0x90)) {
                setBytes(pid, INF_AMMO_TOTAL_LOCATION, INF_AMMO_TOTAL_ORIGINAL, INF_AMMO_INST_SIZE);
                setBytes(pid, INF_AMMO_MAG_LOCATION, INF_AMMO_MAG_ORIGINAL, INF_AMMO_INST_SIZE);
                return true;
            }
            return false;
        }
    }
}
