#include "player.hpp"
#include <cmath>

#include "../memory.hpp"

namespace Trainer {
    namespace Player {
        // Offset from player base
        uintptr_t HEALTH_OFFSET = 0x540;
        uintptr_t ARMOR_OFFSET = HEALTH_OFFSET + 0x8;
        
        // Offset from game base
        uintptr_t MONEY_OFFSET = 0x0077ce50;
        uintptr_t MONEY_ANIM_OFFSET = MONEY_OFFSET + 0x4;

        /*
            This address always contains a pointer to the player, you can find this for
            any game by quite a few different means: lookup `multilevel pointers` online
            and you will mostly find resources about finding it with dynamic analysis,
            I however found that for GTA:SA it was much easier to use static analysis
            with Ghidra to find it.
        */
        uintptr_t PLAYER_POINTER_OFFSET = 0x0077cd98;

        void printState(pid_t pid) {
            auto baseAddress = getBaseAddress(pid);
            uintptr_t playerBase = getValue<uint32_t>(pid, baseAddress + PLAYER_POINTER_OFFSET);

            float_t health = Trainer::getValue<float_t>(pid, playerBase + HEALTH_OFFSET);
            float_t armor = Trainer::getValue<float_t>(pid, playerBase + ARMOR_OFFSET);
            int32_t money = Trainer::getValue<int32_t>(pid, baseAddress + MONEY_OFFSET);
    
            printf("Player State:\n");
            printf("\tHealth: %f\n", health);
            printf("\tArmor: %f\n", armor);
            printf("\tMoney: %d\n", money);
        }

        bool setMoney(pid_t pid, int32_t value) {
            return modifyValue(pid, getBaseAddress(pid) + MONEY_OFFSET, value);
        }

        bool setMoneyInstant(pid_t pid, int32_t value) {
            auto baseAddress = getBaseAddress(pid);

            bool success = true;
            if(!modifyValue(pid, baseAddress + MONEY_OFFSET, value)) success = false;
            if(!modifyValue(pid, baseAddress + MONEY_ANIM_OFFSET, value)) success = false;
            return success;
        }
    }
}
