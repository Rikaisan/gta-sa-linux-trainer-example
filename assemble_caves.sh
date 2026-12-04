#!/usr/bin/env bash

ASM_DIR="src/cheats/asm"

create_header_file() {
    local out_file="$ASM_DIR/$1.hpp"

    echo -e "#include <cstdint>\n" > "$out_file"
    nasm "$ASM_DIR/${1}_jmp.asm" -o >(echo -e "const uint8_t JMP_TO_CAVE[] = {\n$(xxd -iu)\n};\n" >> "$out_file")
    nasm "$ASM_DIR/${1}_cave.asm" -o >(echo -e "const uint8_t CAVE[] = {\n$(xxd -iu)\n};\n" >> "$out_file")
}

create_header_file duplicate_ammo