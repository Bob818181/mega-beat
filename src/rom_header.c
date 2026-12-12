#include <genesis.h>

/* Intestazione della cartuccia. Fine ROM e checksum vengono corretti da tools/fix_header.py. */
__attribute__((externally_visible))
const ROMHeader rom_header = {
    "SEGA MEGA DRIVE ",
    "(C)MBEAT 2026.DE",
    "MEGA BEAT                                       ",
    "MEGA BEAT                                       ",
    "GM 00000000-00",
    0x0000,
    "J               ",
    0x00000000,
    0x000FFFFF,
    0xE0FF0000,
    0xE0FFFFFF,
    "  ",
    0x0000,
    0x00000000,
    0x00000000,
    "            ",
    "BEAT EM UP ORIGINALE PER MEGA DRIVE     ",
    "JUE             "
};
