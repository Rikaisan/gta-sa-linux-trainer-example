#include "process.hpp"
#include <cstdio>
#include <cstdlib>
#include <sys/uio.h>
#include <filesystem>
#include <fstream>

/*
    If we want to modify the game code instead of its heap, we need to
    modify its mem file directly. Surprisingly, this does not require
    any special root permissions or ptrace attached.
*/
namespace Trainer {    
	std::optional<std::vector<uint8_t>> getBytes(pid_t pid, uintptr_t location, size_t len) {
        auto memPath = std::filesystem::path("/proc") / std::to_string(pid) / "mem";
        std::ifstream stream = std::ifstream(memPath, std::ios_base::in | std::ios_base::binary);
        if (stream.is_open()) {
            stream.seekg(location);
            if (stream.fail()) {
                stream.close();
                return {};
            }
    
            auto buffer = std::vector<uint8_t>();
            buffer.reserve(len);
    
            for (size_t i = 0; i < len; i++)
                buffer.push_back(stream.get());
            
            stream.close();
    
            return buffer;
        }
        return {};
    }

    bool setBytes(pid_t pid, uintptr_t location, const uint8_t* bytes, size_t len) {
        auto memPath = std::filesystem::path("/proc") / std::to_string(pid) / "mem";
        auto stream = std::ofstream(memPath, std::ios_base::out | std::ios_base::binary);
        if (stream.is_open()) {
            stream.seekp(location);
            if (stream.fail()) {
                stream.close();
                return false;
            }

            auto iter = bytes;
            for (size_t i = 0; i < len; i++)
                stream.put(*iter++);
            
            stream.close();
    
            return true;
        }
        return false;
    }

    bool fillBytes(pid_t pid, uintptr_t location, uint8_t byte, size_t times) {
        auto memPath = std::filesystem::path("/proc") / std::to_string(pid) / "mem";
        auto stream = std::ofstream(memPath, std::ios_base::out | std::ios_base::binary);
        if (stream.is_open()) {
            stream.seekp(location);
            if (stream.fail()) {
                stream.close();
                return false;
            }

            for (size_t i = 0; i < times; i++)
                stream.put(byte);
            
            stream.close();
    
            return true;
        }
        return false;
    }
}
