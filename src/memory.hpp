#pragma once
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cerrno>
#include <string>
#include <sys/uio.h>
#include <stdio.h>

#include "util.hpp"

namespace Trainer {
    struct Perms {
        bool r = false;
        bool w = false;
        bool x = false;

        Perms() = default;
        Perms(std::string_view from);
    };

    /*
        We don't really need all of the fields of the mem map at the moment,
        but I still like to parse it completely, as we will use the perms if
        we ever decide to do AOB pattern matching.
    */
    struct MemMap {
        uintptr_t start;
        uintptr_t end;
        Perms perms;
        uintptr_t offset;
        std::string dev;
        uint64_t inode;
        std::string pathname;
        size_t size;

        MemMap(std::istringstream stream);
    };

    std::vector<MemMap> getMemMaps(pid_t pid);
    uintptr_t getBaseAddress(pid_t pid);

    /*
        These functions only work on the heap! If we try to overwrite the
        game's code they will fail. For modifying the game's code, look at
        `process.cpp`
    */

    template <typename T>
    T getValue(pid_t pid, uintptr_t location) {
        T read_value;
        struct iovec local[1], remote[1];
        local->iov_base = &read_value;
        local->iov_len = sizeof(T);
        remote->iov_base = (T*)location;
        remote->iov_len = sizeof(T);
        int nread = process_vm_readv(pid, local, 1, remote, 1, 0);
        if (nread == -1) {
            printf("Error while reading address: %p\n", (T*)location);
            printErrorMeaning(errno);
        }
        return read_value;
    }

    template <typename T>
    bool modifyValue(pid_t pid, uintptr_t location, T newValue) {
        struct iovec local[1], remote[1];
        local->iov_base = &newValue;
        local->iov_len = sizeof(T);
        remote->iov_base = (T*)location;
        remote->iov_len = sizeof(T);
        int nwrite = process_vm_writev(pid, local, 1, remote, 1, 0);
        if (nwrite == -1) {
            printf("Error while writing address: %p\n", (T*)location);
            printErrorMeaning(errno);
            return false;
        }
        return true;
    }
}
