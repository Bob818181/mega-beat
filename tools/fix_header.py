#!/usr/bin/env python3
"""Corregge l'intestazione della ROM Mega Drive e la copia nella destinazione.

- indirizzo di fine ROM (0x1A4) = dimensione reale - 1
- checksum (0x18E) = somma delle parole a 16 bit da 0x200 alla fine
Uso: fix_header.py IN.bin OUT.bin
"""
import struct, sys

src, dst = sys.argv[1], sys.argv[2]
rom = bytearray(open(src, "rb").read())
if len(rom) < 0x200 or rom[0x100:0x104] != b"SEGA":
    sys.exit("fix_header: %s non sembra una ROM Mega Drive" % src)
if len(rom) & 1:
    rom.append(0)
struct.pack_into(">I", rom, 0x1A4, len(rom) - 1)
body = rom[0x200:]
chk = sum(struct.unpack(">%dH" % (len(body) // 2), body)) & 0xFFFF
struct.pack_into(">H", rom, 0x18E, chk)
open(dst, "wb").write(rom)
print("ROM %s: %d KB, checksum %04X" % (dst, len(rom) // 1024, chk))
