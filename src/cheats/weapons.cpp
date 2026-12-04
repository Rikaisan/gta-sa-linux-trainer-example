#include "weapons.hpp"

#include <cstdint>
#include "../process.hpp"
#include "../util.hpp"

namespace Trainer {
	namespace Weapons {
        // Example on replacing the game's code for code of the same or less size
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

        /*
        Example on what to do when our desired code is bigger than the available space:
        we inject code written by us in an unused area of memory (usually at the end of
        the executable) and then we jump to that location, execute our code and jump back
        to the next instruction in line.

        I couldn't find a way to assemble a string of x86 ASM into bytes, so I hard coded
        the bytes by assembling my code on https://defuse.ca/online-x86-assembler.htm first.
        */
        namespace DuplicateAmmo {
            const uintptr_t GOTO_CAVE_LOCATION = 0x007428af;
            const uint8_t ORIGINAL_INSTRUCTIONS[] = { 0x48, 0x89, 0x46, 0x08, 0x8B, 0x46, 0x0C };
            const uint8_t GOTO_CAVE[] = { 0xBB, 0x31, 0xAC, 0x2F, 0x01, 0xFF, 0xE3 };
            /*** Go To Cave ***
                mov ebx,0x12FAC31
                jmp ebx
            */

            const uintptr_t CAVE_LOCATION = 0x12FAC31;
            const uint8_t CAVE[] = { 0xBB, 0x02, 0x00, 0x00, 0x00, 0xF7, 0xE3, 0x89, 0x46, 0x08, 0x8B, 0x46, 0x0C, 0xBB, 0xB6, 0x28, 0x74, 0x00, 0xFF, 0xE3 };
            /*** Cave ***
                mov ebx,0x2
                mul ebx
                mov DWORD PTR [esi+0x8],eax
                mov eax,DWORD PTR [esi+0xc]
                mov ebx,0x7428b6
                jmp ebx
            */

            bool enable(pid_t pid) {
                if (!isEnabled(pid)) {
                    setBytes(pid, GOTO_CAVE_LOCATION, GOTO_CAVE, sizeof(GOTO_CAVE));

                    // Only write the cave if we have not done it yet
                    auto firstCaveByte = getBytes(pid, CAVE_LOCATION, 1);
                    if (firstCaveByte.has_value() && firstCaveByte.value().at(0) == 0) {
                        setBytes(pid, CAVE_LOCATION, CAVE, sizeof(CAVE));
                    }

                    return true;
                }
                return false;
            }
    
            bool disable(pid_t pid) {
                if (isEnabled(pid)) {
                    setBytes(pid, GOTO_CAVE_LOCATION, ORIGINAL_INSTRUCTIONS, sizeof(ORIGINAL_INSTRUCTIONS));
                    return true;
                }
                return false;
            }

            bool isEnabled(pid_t pid) {
                auto bytes = getBytes(pid, GOTO_CAVE_LOCATION, sizeof(ORIGINAL_INSTRUCTIONS));
                return !(bytes.has_value() && areEqual(bytes.value(), ORIGINAL_INSTRUCTIONS));
            }
        }
    }
}
