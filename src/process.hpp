#pragma once
#include <sys/types.h>
#include <cstdint>
#include <optional>
#include <vector>


namespace Trainer {
	std::optional<std::vector<uint8_t>> getBytes(pid_t pid, uintptr_t location, size_t len);
    bool setBytes(pid_t pid, uintptr_t location, const uint8_t* bytes, size_t len);
    bool fillBytes(pid_t pid, uintptr_t location, uint8_t byte, size_t times);
}
