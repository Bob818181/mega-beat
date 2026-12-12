#!/usr/bin/env python3
"""Monta il foglio di sprite di un personaggio a partire da una descrizione JSON.

Per ogni animazione prende le figure indicate dalle immagini sorgente (sfondo magenta), le porta
alla scala comune, le quantizza sulla palette fissa del personaggio, aggiunge il contorno e le
dispone su una griglia (una riga per animazione) con i piedi sul bordo basso, centrati.
Produce:
  res/<dir>/<name>.png         foglio per rescomp (PNG indicizzato, indice 0 trasparente)
  res/<dir>/<name>_anims.h     costanti e durate per il codice C
Uso: build_sprites.py res/player/hero.json [--preview OUT.png]
"""
import argparse, json, os, sys
import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sprite_convert import key_magenta, figures, downscale   # noqa: E402

WGT = np.array([2.0, 4.0, 3.0])


def anchor_x(mask, mode="torso"):
    """punto d'appoggio orizzontale. "torso": baricentro della fascia del busto (25-55% dell'altezza),
    stabile nella camminata (i piedi si allargano e stringono a ogni passo); "feet": baricentro del 15% inferiore"""
    h = mask.shape[0]
    band = mask[int(h * 0.85):] if mode == "feet" else mask[int(h * 0.25):int(h * 0.55)]
    xs = np.nonzero(band)[1]
    return int(round(xs.mean())) if len(xs) else mask.shape[1] // 2


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("json"); ap.add_argument("--preview", default="")
    a = ap.parse_args()
    cfg = json.load(open(a.json))
    base = os.path.dirname(os.path.abspath(a.json))
    fw, fh = cfg["frame"]
    assert fw % 8 == 0 and fh % 8 == 0
    pal = np.array([[int(v) * 36 for v in t.split(",")] for t in cfg["palette"].split()], float)
    assert len(pal) == 15, "servono 15 colori"
    maxf = max(len(an["figures"]) for an in cfg["anims"])
    sheet = np.zeros((fh * len(cfg["anims"]), fw * maxf), np.uint8)
    cache = {}
    warn = []
    for r, an in enumerate(cfg["anims"]):
        assert len(an["durations"]) == len(an["figures"]), an["name"] + ": durate e figure diverse"
        src = os.path.join(base, an["src"])
        if src not in cache:
            img = np.array(Image.open(src).convert("RGB"), float)
            al = key_magenta(img)
            cache[src] = (img, al, figures(al))
        img, al, figs = cache[src]
        ref = figs[an.get("ref", 0)]
        # "height" per animazione: altezza della figura di riferimento di quel foglio (default: globale)
        scale = an.get("height", cfg["height"]) / (ref[3] - ref[1])
        for c, fi in enumerate(an["figures"]):
            x0, y0, x1, y1 = figs[fi]
            col, alpha = downscale(img[y0:y1, x0:x1], al[y0:y1, x0:x1], scale)
            m = alpha > 0.5
            idx = ((((col[:, :, None] - pal[None, None]) ** 2) * WGT).sum(-1)).argmin(-1) + 1
            pad = np.pad(m, 1)
            edge = m & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
            idx[edge] = 1
            idx[~m] = 0
            h, w = idx.shape
            ax = anchor_x(m, an.get("anchor", "torso"))
            ox = fw // 2 - ax + an.get("dx", 0)
            oy = fh - 1 - h + an.get("dy", 0)
            # ritaglio dentro il riquadro del frame
            sx0, sy0 = max(0, -ox), max(0, -oy)
            sx1, sy1 = min(w, fw - ox), min(h, fh - oy)
            if sx0 > 0 or sy0 > 0 or sx1 < w or sy1 < h:
                warn.append("%s[%d] tagliato (%dx%d in %dx%d)" % (an["name"], c, w, h, fw, fh))
            dst = sheet[r * fh + oy + sy0: r * fh + oy + sy1, c * fw + ox + sx0: c * fw + ox + sx1]
            srcp = idx[sy0:sy1, sx0:sx1]
            dst[srcp > 0] = srcp[srcp > 0]
    name = cfg["name"]
    out_png = os.path.join(base, name + ".png")
    im = Image.fromarray(sheet, "P")
    flat = [255, 0, 255] + [int(v) for v in pal.reshape(-1)]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(out_png, transparency=0)
    up = name.upper()
    with open(os.path.join(base, name + "_anims.h"), "w") as f:
        f.write("/* generato da tools/build_sprites.py da %s: non modificare */\n" % os.path.basename(a.json))
        f.write("/* includere dopo animation.h (AnimDef) */\n#ifndef %s_ANIMS_H\n#define %s_ANIMS_H\n\n" % (up, up))
        f.write("#define %s_FRAME_W %d\n#define %s_FRAME_H %d\n\n" % (up, fw, up, fh))
        for i, an in enumerate(cfg["anims"]):
            f.write("#define %s_ANIM_%s %d\n" % (up, an["name"], i))
        f.write("#define %s_NUM_ANIMS %d\n\n" % (up, len(cfg["anims"])))
        for an in cfg["anims"]:
            f.write("static const u8 %s_dur_%s[] = { %s };\n" % (name, an["name"].lower(), ", ".join(str(d) for d in an["durations"])))
        f.write("\nstatic const AnimDef %s_anims[%s_NUM_ANIMS] = {\n" % (name, up))
        for an in cfg["anims"]:
            f.write("    { %d, %s, %s_dur_%s },\n" % (len(an["figures"]), "ANIM_LOOP" if an.get("loop") else "0", name, an["name"].lower()))
        f.write("};\n\n#endif\n")
    print("%s: %d animazioni, griglia %dx%d frame da %dx%d" % (out_png, len(cfg["anims"]), maxf, len(cfg["anims"]), fw, fh))
    for w_ in warn: print("ATTENZIONE:", w_)
    if a.preview:
        rgb = np.array(im.convert("RGB")); rgb[sheet == 0] = (40, 44, 70)
        Image.fromarray(rgb).resize((rgb.shape[1] * 2, rgb.shape[0] * 2), Image.NEAREST).save(a.preview)


if __name__ == "__main__":
    main()
