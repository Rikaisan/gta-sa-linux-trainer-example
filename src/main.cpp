#include <print>
#include <cstdint>
#include <sys/types.h>

#include "cheats/player.hpp"
#include "cheats/weapons.hpp"
#include "util.hpp"

int main(int argc, char* argv[]) {
    auto pidResult = Trainer::getTargetPid();

    if (!pidResult.has_value()) {
        std::println("GTA San Andreas not open or not found.");
        return 1;
    }

    pid_t pid = pidResult.value();

    // We could reduce a lot of code here with macros, but I don't want this example project to have over-engineered code.
    if (argc <= 1) {
        std::println("Usage: trainer <dupammo|infammo|imoney|money|state> [options]");
    } else {
        std::string_view cmd = argv[1];
        if (cmd == "state") {
            Trainer::Player::printState(pid);
        } else if (cmd == "money") {
            if (argc < 3) {
                std::println("Sets the player money");
                std::println("Usage: money <amount>");
                return 2;
            }

            int32_t amount = atoi(argv[2]);
            if(Trainer::Player::setMoney(pid, amount)) {
                std::println("Money set!");
            } else {
                std::println("Couldn't modify money!");
                return 3;
            }
        } else if (cmd == "imoney") {
            if (argc < 3) {
                std::println("Sets the player money and skips the rolling animation");
                std::println("Usage: imoney <amount>");
                return 2;
            }

            int32_t amount = atoi(argv[2]);
            if(Trainer::Player::setMoneyInstant(pid, amount)) {
                std::println("Money set!");
            } else {
                std::println("Couldn't modify money!");
                return 3;
            }
        } else if (cmd == "infammo") {
            if (argc < 3) {
                std::println("Enables/Disables infinite ammo");
                std::println("Usage: infammo <on|off>");
                return 2;
            }

            std::string_view subcmd = argv[2];

            if (subcmd == "on") {
                if (Trainer::Weapons::InfiniteAmmo::enable(pid))
                    std::println("Infinite ammo enabled!");
                else
                    std::println("Infinite ammo already enabled!");
            } else if (subcmd == "off") {
                if (Trainer::Weapons::InfiniteAmmo::disable(pid))
                    std::println("Infinite ammo disabled!");
                else
                    std::println("Infinite ammo already disabled!");
            } else {
                std::println("Enables/Disables infinite ammo");
                std::println("Usage: infammo <on|off>");
                return 2;
            }
        } else if (cmd == "dupammo") {
            if (argc < 3) {
                std::println("Enables/Disables duplicate ammo");
                std::println("Usage: dupammo <on|off>");
                return 2;
            }

            std::string_view subcmd = argv[2];

            if (subcmd == "on") {
                if (Trainer::Weapons::DuplicateAmmo::enable(pid))
                    std::println("Duplicate ammo enabled!");
                else
                    std::println("Duplicate ammo already enabled!");
            } else if (subcmd == "off") {
                if (Trainer::Weapons::DuplicateAmmo::disable(pid))
                    std::println("Duplicate ammo disabled!");
                else
                    std::println("Duplicate ammo already disabled!");
            } else {
                std::println("Enables/Disables duplicate ammo");
                std::println("Usage: dupammo <on|off>");
                return 2;
            }
        }
    }
    return 0;
}