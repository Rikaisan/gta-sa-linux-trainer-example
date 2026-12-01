#pragma once
#include <cstdint>
#include <sys/types.h>

namespace Trainer {
    namespace Player {
        void printState(pid_t pid);
        bool setMoney(pid_t pid, int32_t value);
        bool setMoneyInstant(pid_t pid, int32_t value);
    }
}
