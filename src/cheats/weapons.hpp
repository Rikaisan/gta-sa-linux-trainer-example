#pragma once
#include <sys/types.h>

namespace Trainer {
	namespace Weapons {
        namespace InfiniteAmmo {
            bool enable(pid_t pid);
            bool disable(pid_t pid);
            bool isEnabled(pid_t pid);
        }

        namespace DuplicateAmmo {
            bool enable(pid_t pid);
            bool disable(pid_t pid);
            bool isEnabled(pid_t pid);
        }
    }
}
