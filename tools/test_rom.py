#!/usr/bin/env python3
"""Test automatici della ROM: intestazione, avvio su Genesis Plus GX e su BlastEm.

Uso: test_rom.py ROM [--no-blastem]
Esce con codice 1 se un test fallisce. Le schermate vanno in build/test/.
"""
import os, struct, subprocess, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
OUT = os.path.join(ROOT, "build", "test")
results = []

def check(name, ok, info=""):
    results.append((name, ok))
    print("[%s] %s %s" % ("OK " if ok else "FAIL", name, info))

def symbols():
    syms = {}
    for line in open(os.path.join(ROOT, "build", "release", "symbol.txt")):
        p = line.split()
        if len(p) >= 3:
            syms[p[2]] = int(p[0], 16)
    return syms

def ram_read(ram, addr, size):
    a = addr & 0xFFFF
    b = bytes(ram[(a + i) ^ 1] for i in range(size))   # la RAM del core e' a parole scambiate
    return int.from_bytes(b, "big")

def png_info(path):
    from PIL import Image
    im = Image.open(path).convert("RGB")
    return im, len(im.getcolors(1 << 20))

def main():
    rom_path = sys.argv[1]
    os.makedirs(OUT, exist_ok=True)
    rom = open(rom_path, "rb").read()

    # 1. intestazione
    check("intestazione SEGA", rom[0x100:0x104] == b"SEGA")
    end = struct.unpack(">I", rom[0x1A4:0x1A8])[0]
    check("fine ROM nell'intestazione", end == len(rom) - 1, "(%X)" % end)
    chk = sum(struct.unpack(">%dH" % ((len(rom) - 0x200) // 2), rom[0x200:])) & 0xFFFF
    check("checksum", chk == struct.unpack(">H", rom[0x18E:0x190])[0], "(%04X)" % chk)
    check("dimensione multipla di 128 KB", len(rom) % 0x20000 == 0, "(%d KB)" % (len(rom) // 1024))

    # 2. Genesis Plus GX: 300 frame, tasto B premuto ai frame 200-210
    prefix = os.path.join(OUT, "gpgx")
    ram_file = os.path.join(OUT, "gpgx_ram.bin")
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "mdshot.py"), rom_path, prefix, "205,300",
                        "--input", "200-210:B", "--ram", ram_file], capture_output=True, text=True)
    check("Genesis Plus GX: esecuzione", r.returncode == 0, r.stderr.strip()[-200:])
    if r.returncode == 0:
        syms, ram = symbols(), open(ram_file, "rb").read()
        boot = ram_read(ram, syms["gameBootOk"], 2)
        frames = ram_read(ram, syms["gameFrame"], 4)
        check("Genesis Plus GX: inizializzazione completata", boot == 0xB007, "(gameBootOk=%04X)" % boot)
        check("Genesis Plus GX: il gioco avanza ogni frame", 250 <= frames <= 300, "(gameFrame=%d dopo 300 frame)" % frames)
        im, ncol = png_info(prefix + "_300.png")
        check("Genesis Plus GX: immagine 320x224", im.size == (320, 224), str(im.size))
        check("Genesis Plus GX: schermata disegnata", ncol >= 10, "(%d colori)" % ncol)
        # input: con B premuto (frame 205) la riga TASTI deve cambiare rispetto a nessun tasto (frame 300)
        from PIL import ImageChops
        a = png_info(prefix + "_205.png")[0].crop((112, 128, 184, 136))
        b = im.crop((112, 128, 184, 136))
        check("Genesis Plus GX: lettura del joypad", ImageChops.difference(a, b).getbbox() is not None)

    # 3. BlastEm
    if "--no-blastem" not in sys.argv:
        shot = os.path.join(OUT, "blastem.png")
        if os.path.exists(shot): os.remove(shot)
        subprocess.run([os.path.join(ROOT, "tools", "blastem_shot.sh"), rom_path, shot, "5"], capture_output=True)
        ok = os.path.exists(shot)
        ncol = png_info(shot)[1] if ok else 0
        check("BlastEm: schermata disegnata", ok and ncol >= 10, "(%d colori)" % ncol)

    failed = [n for n, ok in results if not ok]
    print("\n%d test, %d falliti" % (len(results), len(failed)))
    sys.exit(1 if failed else 0)

if __name__ == "__main__":
    main()
