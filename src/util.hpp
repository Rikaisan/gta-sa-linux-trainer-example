#pragma once
#include <optional>
#include <sys/types.h>
#include <vector>

namespace Trainer {
	void printErrorMeaning(int err);
    std::optional<pid_t> getTargetPid();

    // Up to the user to check that len(a) == len(b)    
    template <typename T>
    bool areEqual(const std::vector<T>& a, const T* b) {
        for (size_t i = 0; i < a.size(); i++) {
            if (a.at(i) != b[i]) return false;
        }
        return true;
    }

    template <typename T>
    bool isFilledWith(const std::vector<T>& a, T b) {
        for (size_t i = 0; i < a.size(); i++) {
            if (a.at(i) != b) return false;
        }
        return true;
    }
}
