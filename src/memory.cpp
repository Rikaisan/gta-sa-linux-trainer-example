#include "memory.hpp"
#include <fstream>
#include <sstream>

namespace Trainer {
    Perms::Perms(std::string_view from) {
        if (from[0] == 'r') this->r = true;
        if (from[1] == 'w') this->w = true;
        if (from[2] == 'x') this->x = true;
    }

    MemMap::MemMap(std::istringstream stream) {
        std::string range;
        std::string perms;
        std::string offset;

        stream >> range;
        stream >> perms;
        stream >> offset;
        stream >> this->dev;
        stream >> this->inode;
        this->pathname = stream.str(); // Consumes the rest of the stream

        this->perms = Perms(perms);
        this->offset = std::stoul(offset, 0, 16);

        auto range_middle = range.find('-');
        this->start = std::stoul(range.substr(0, range_middle), 0, 16);
        this->end = std::stoul(range.substr(range_middle + 1), 0, 16);
        this->size = this->end - this->start;
    }

    std::vector<MemMap> getMemMaps(pid_t pid) {
        std::vector<MemMap> maps;
        auto file = std::ifstream(std::format("/proc/{}/maps", pid));
        std::string line;
        while (std::getline(file, line)) {
            // There's probably a better way to do this, but we don't need to worry about that for our small application
            maps.push_back(MemMap(std::istringstream(line)));
        }
        return maps;
    }

    uintptr_t getBaseAddress(pid_t pid) {
        auto maps = getMemMaps(pid);
        for (auto map : maps) {
            if (map.pathname.ends_with("gta-sa.exe"))
                return map.start;
        }
        return 0; // Should be unreachable
    }
}
