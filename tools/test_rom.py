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

    # 2. Genesis Plus GX: partita giocata da uno script di tasti, stato letto dalla RAM in vari momenti
    prefix = os.path.join(OUT, "gpgx")
    script = ("61-120:R;121-150:L;151-180:RD;181-268:U;270-271:C;"
              "330-331:B;338-339:B;380-381:A;400-700:R")
    ramf = [60, 120, 150, 180, 269, 280, 320, 334, 350, 384, 700]
    syms = symbols()
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "mdshot.py"), rom_path, prefix, "280,700",
                        "--input", script, "--ram-frames", ",".join(map(str, ramf)),
                        "--poke", "%X=1" % syms["debugNoEnemies"]], capture_output=True, text=True)
    check("Genesis Plus GX: esecuzione", r.returncode == 0, r.stderr.strip()[-200:])
    if r.returncode == 0:
        ram = {f: open("%s_ram_%d.bin" % (prefix, f), "rb").read() for f in ramf}
        def rd(f, sym, off, size, signed=False):
            v = ram_read(ram[f], syms[sym] + off, size)
            if signed and v >= 1 << (8 * size - 1): v -= 1 << (8 * size)
            return v
        P = lambda f: dict(state=rd(f, "player", 1, 1), x=rd(f, "player", 4, 4, True) / 16,
                           y=rd(f, "player", 8, 4, True) / 16, z=rd(f, "player", 12, 4, True) / 16,
                           facing=rd(f, "player", 28, 1, True))
        p = {f: P(f) for f in ramf}
        boot = rd(700, "gameBootOk", 0, 2)
        check("inizializzazione completata", boot == 0xB007, "(gameBootOk=%04X)" % boot)
        frames = rd(700, "gameFrame", 0, 4)
        check("il gioco avanza ogni frame", 640 <= frames <= 700, "(gameFrame=%d dopo 700)" % frames)
        check("fermo: stato IDLE", p[60]["state"] == 0, str(p[60]))
        dx = p[120]["x"] - p[60]["x"]
        check("destra: cammina (stato WALK, ~1,5 px/frame)", p[120]["state"] == 1 and 80 <= dx <= 95, "(dx=%.1f)" % dx)
        check("sinistra: si gira", p[150]["facing"] == -1 and p[150]["x"] < p[120]["x"])
        check("diagonale giu'-destra: x e y aumentano", p[180]["x"] > p[150]["x"] and p[180]["y"] > p[150]["y"],
              "(dx=%.1f dy=%.1f)" % (p[180]["x"] - p[150]["x"], p[180]["y"] - p[150]["y"]))
        check("su: si ferma al limite del pavimento (y=132)", p[269]["y"] == 132, "(y=%.1f)" % p[269]["y"])
        check("salto: in aria (stato JUMP, z>0)", p[280]["state"] == 5 and p[280]["z"] > 20, "(z=%.1f)" % p[280]["z"])
        check("salto: atterra (z=0, IDLE)", p[320]["z"] == 0 and p[320]["state"] == 0)
        check("pugno (B): stato PUNCH1", p[334]["state"] == 2)
        check("B,B a vuoto: la combo non prosegue senza colpire (di nuovo PUNCH1)", p[350]["state"] == 2,
              "(stato=%d)" % p[350]["state"])
        check("calcio (A): stato KICK", p[384]["state"] == 4)
        cam = rd(700, "cameraX", 0, 2, True)
        sx = p[700]["x"] - cam
        check("scorrimento: la telecamera segue", cam > 200 and 100 <= sx <= 300, "(cameraX=%d, eroe a x=%d sullo schermo)" % (cam, sx))
        im, ncol = png_info(prefix + "_700.png")
        check("immagine 320x224 disegnata", im.size == (320, 224) and ncol >= 16, "(%d colori)" % ncol)

    # 3. combattimento: il giocatore automatico gioca la partita vera
    import json
    def bot(*args):
        r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "bot.py"), rom_path] + list(args),
                           capture_output=True, text=True)
        try: return json.loads(r.stdout.strip().splitlines()[-1])
        except Exception: return {"error": r.stderr[-300:]}
    b = bot("--shots", os.path.join(OUT, "bot"))
    check("partita: il bot vince (tutti i nemici sconfitti)", b.get("result") == 1, json.dumps(b))
    check("combattimento: i colpi vanno a segno e danno punti", b.get("hits", 0) >= 10 and b.get("score", 0) > 0)
    check("combo B-B-B: il terzo colpo e' il calcio che atterra", b.get("combo_kicks", 0) >= 1)
    check("i nemici attaccano e fanno danno", b.get("player_hp", 100) < 100 or b.get("lives", 3) < 3)
    g = bot("--passive", "--frames", "9000")
    check("partita: senza difendersi arriva il game over", g.get("result") == 2 and g.get("lives") == 0, json.dumps(g))
    gap = g.get("min_damage_gap")
    check("invulnerabilita' dopo un colpo (>= 60 frame tra due danni)", gap is not None and gap >= 60, "(minimo %s frame)" % gap)

    # 4. BlastEm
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
