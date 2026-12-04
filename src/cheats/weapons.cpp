#include "weapons.hpp"

#include <cstdint>
#include "../process.hpp"
#include "../util.hpp"

namespace Trainer {
	namespace Weapons {
        namespace InfiniteAmmo {        
            const uint8_t INST_SIZE = 3;
            const uintptr_t TOTAL_LOCATION = 0x007428e6;
            const uint8_t TOTAL_ORIGINAL[] = { 0xff, 0x4e, 0xc };
    
            const uintptr_t MAG_LOCATION = 0x007428b0;
            const uint8_t MAG_ORIGINAL[] = { 0x89, 0x46, 0x8 };
    
            bool enable(pid_t pid) {
                if (!isEnabled(pid)) {
                    fillBytes(pid, TOTAL_LOCATION, 0x90, INST_SIZE);
                    fillBytes(pid, MAG_LOCATION, 0x90, INST_SIZE);
                    return true;
                }
                return false;
            }
    
            bool disable(pid_t pid) {
                if (isEnabled(pid)) {
                    setBytes(pid, TOTAL_LOCATION, TOTAL_ORIGINAL, INST_SIZE);
                    setBytes(pid, MAG_LOCATION, MAG_ORIGINAL, INST_SIZE);
                    return true;
                }
                return false;
            }

            bool isEnabled(pid_t pid) {
                auto currentTotalBytes = getBytes(pid, TOTAL_LOCATION, INST_SIZE);
                auto currentMagBytes = getBytes(pid, MAG_LOCATION, INST_SIZE);
                return currentTotalBytes.has_value() && isFilledWith<uint8_t>(currentTotalBytes.value(), 0x90)
                && currentMagBytes.has_value() && isFilledWith<uint8_t>(currentMagBytes.value(), 0x90);
            }
        }
    }
}
