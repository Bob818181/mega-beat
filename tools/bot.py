#!/usr/bin/env python3
"""Giocatore automatico: gioca la ROM leggendo la RAM (posizioni di protagonista e nemici).

Uso: bot.py ROM [--frames N] [--passive] [--shots PREFIX]
  --passive   resta fermo senza difendersi (per verificare il game over)
  --shots     salva una schermata ogni 300 frame e alla fine
Stampa una riga JSON finale: risultato (1 vittoria, 2 game over, 0 nessuno), frame, vite, punti, colpi.
"""
import argparse, ctypes as C, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mdshot as M  # noqa: E402

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
ENT_SIZE = 52          # sizeof(Entity): vedi src/entity.h
ES_KNOCKDOWN, ES_DOWN, ES_DEAD = 4, 5, 7


def symbols():
    s = {}
    for line in open(os.path.join(ROOT, "build", "release", "symbol.txt")):
        p = line.split()
        if len(p) >= 3: s[p[2]] = int(p[0], 16) & 0xFFFF
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("rom"); ap.add_argument("--frames", type=int, default=12000)
    ap.add_argument("--passive", action="store_true"); ap.add_argument("--shots", default="")
    a = ap.parse_args()
    syms = symbols()
    lib = C.CDLL(M.CORE)
    st = {"fmt": 0, "frame": None, "keys": set()}

    def env(cmd, data):
        cmd &= 0xffff
        if cmd == 10: st["fmt"] = C.cast(data, C.POINTER(C.c_int))[0]; return True
        if cmd in (9, 31): C.cast(data, C.POINTER(C.c_char_p))[0] = b"/tmp"; return True
        if cmd == 3: C.cast(data, C.POINTER(C.c_bool))[0] = True; return True
        return False

    def video(data, w, h, pitch):
        if data: st["frame"] = (C.string_at(data, pitch * h), w, h, pitch)

    cbs = [M.ENV(env), M.VIDEO(video), M.AUDIO(lambda l, r: None), M.AUDIOB(lambda d, n: n),
           M.POLL(lambda: None), M.STATE(lambda port, dev, idx, kid: int(port == 0 and kid in st["keys"]))]
    lib.retro_set_environment(cbs[0]); lib.retro_init()
    lib.retro_set_video_refresh(cbs[1]); lib.retro_set_audio_sample(cbs[2])
    lib.retro_set_audio_sample_batch(cbs[3]); lib.retro_set_input_poll(cbs[4]); lib.retro_set_input_state(cbs[5])
    data = open(a.rom, "rb").read(); buf = C.create_string_buffer(data, len(data))
    gi = M.GameInfo(a.rom.encode(), C.cast(buf, C.c_void_p), len(data), None)
    lib.retro_load_game.restype = C.c_bool
    assert lib.retro_load_game(C.byref(gi))
    lib.retro_set_controller_port_device(0, 1)
    lib.retro_get_memory_data.restype = C.c_void_p
    ram_ptr = lib.retro_get_memory_data(2)

    def rd(r, addr, n, signed=True):
        b = bytes(r[(addr + i) ^ 1] for i in range(n))
        return int.from_bytes(b, "big", signed=signed and n > 1)

    def ent(r, base):
        return dict(state=r[(base + 1) ^ 1], x=rd(r, base + 4, 4) >> 4, y=rd(r, base + 8, 4) >> 4,
                    z=rd(r, base + 12, 4) >> 4, hp=rd(r, base + 30, 2), active=r[(base + 50) ^ 1])

    def shot(n):
        if not a.shots or not st["frame"]: return
        d, w, h, pitch = st["frame"]
        rows = []
        for y in range(h):
            line = d[y * pitch:y * pitch + w * 2]; o = bytearray()
            for x in range(w):
                p = line[x * 2] | (line[x * 2 + 1] << 8)
                o += bytes((((p >> 11) & 31) * 255 // 31, ((p >> 5) & 63) * 255 // 63, (p & 31) * 255 // 31))
            rows.append(bytes(o))
        M.png("%s_%d.png" % (a.shots, n), w, h, rows)

    K = M.KEYS
    result, hits, last_score, end_at = 0, 0, 0, None
    combo_kicks, prev_state, last_hp, last_dmg, min_gap = 0, 0, None, None, None
    for n in range(1, a.frames + 1):
        r = C.string_at(ram_ptr, 65536)
        p = ent(r, syms["player"])
        en = [ent(r, syms["enemies"] + i * ENT_SIZE) for i in range(2)]
        result = r[syms["gameResult"] ^ 1]
        score = rd(r, syms["score"], 4, False)
        if score > last_score: hits += 1; last_score = score
        if p["state"] == 4 and prev_state != 4: combo_kicks += 1     # il bot non preme A: calcio = fine combo
        prev_state = p["state"]
        if last_hp is not None and p["hp"] < last_hp:
            if last_dmg is not None: min_gap = n - last_dmg if min_gap is None else min(min_gap, n - last_dmg)
            last_dmg = n
        last_hp = p["hp"]
        keys = set()
        if not a.passive and not result:
            targets = [e for e in en if e["active"] and e["state"] not in (ES_KNOCKDOWN, ES_DOWN, ES_DEAD)]
            if targets:
                t = min(targets, key=lambda e: abs(e["x"] - p["x"]) + abs(e["y"] - p["y"]))
                side = -1 if t["x"] < p["x"] else 1
                want_x = t["x"] - side * 38
                dx, dy = want_x - p["x"], t["y"] - p["y"]
                if dy > 2: keys.add(K["D"])
                if dy < -2: keys.add(K["U"])
                if abs(dy) <= 4 and abs(t["x"] - p["x"]) <= 50:
                    # ritmo umano: un pugno ogni 8 frame (7,5 al secondo)
                    if n % 8 == 0: keys.add(K["B"])
                    if abs(dx) > 8: keys.add(K["R"] if dx > 0 else K["L"])
                else:
                    if dx > 3: keys.add(K["R"])
                    if dx < -3: keys.add(K["L"])
            elif not any(e["active"] for e in en):
                keys.add(K["R"])
        st["keys"] = keys
        lib.retro_run()
        if n % 300 == 0: shot(n)
        if result and end_at is None: end_at = n
        if end_at is not None and n >= end_at + 90:
            shot(n); break
    r = C.string_at(ram_ptr, 65536)
    print(json.dumps(dict(result=result, frame=end_at or a.frames, lives=r[syms["gameLives"] ^ 1],
                          score=rd(r, syms["score"], 4, False), player_hp=ent(r, syms["player"])["hp"], hits=hits,
                          combo_kicks=combo_kicks, min_damage_gap=min_gap)))


if __name__ == "__main__":
    main()
