#pragma once
#include <sys/types.h>

namespace Trainer {
	namespace Weapons {
        bool enableInfiniteAmmo(pid_t pid);
        bool disableInfiniteAmmo(pid_t pid);
    }
}
