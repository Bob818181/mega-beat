#!/usr/bin/env python3
"""Converte immagini di personaggi (sfondo magenta pieno) in sprite per il Mega Drive.

Passi: scontorno del magenta -> individuazione delle figure -> riduzione alla scala del gioco
(stessa scala per tutti i frame) -> palette di 15 colori sui livelli del Mega Drive -> contorno scuro
-> PNG indicizzato (indice 0 = trasparente).

Uso:
  sprite_convert.py IN.png OUT.png --height 80 [--ref N] [--colors 15] [--palette PAL.png]
    --height  altezza in pixel della figura di riferimento nel gioco
    --ref     indice della figura usata come riferimento per la scala (default: la piu' alta)
    --palette usa la palette di un PNG indicizzato esistente invece di calcolarne una nuova
Le figure vengono affiancate in OUT.png, ciascuna in un riquadro di --frame LxA con i piedi in basso al centro.
"""
import argparse
import numpy as np
from PIL import Image

MD = np.array([0, 36, 72, 108, 144, 180, 216, 252], float)


def to_md(c):
    return MD[np.clip(np.round(np.asarray(c, float) / 36.0), 0, 7).astype(int)]


def key_magenta(a):
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    # magenta: rosso e blu alti, verde basso; misura quanto il pixel "e'" magenta
    m = np.clip((np.minimum(r, b) - g - 60) / 80.0, 0, 1)
    return 1 - m                                  # alpha della figura


def figures(alpha, min_w=30):
    cols = (alpha > 0.5).any(0)
    segs, start = [], None
    for x, v in enumerate(np.append(cols, False)):
        if v and start is None: start = x
        if not v and start is not None:
            if x - start >= min_w: segs.append((start, x))
            start = None
    out = []
    for x0, x1 in segs:
        rows = np.nonzero((alpha[:, x0:x1] > 0.5).any(1))[0]
        out.append((x0, rows.min(), x1, rows.max() + 1))
    return out


def downscale(rgb, alpha, scale):
    h, w = alpha.shape
    nw, nh = max(1, round(w * scale)), max(1, round(h * scale))
    pm = np.dstack([rgb * alpha[..., None], alpha])            # alpha premoltiplicata
    im = Image.fromarray(np.uint8(np.clip(pm[..., :3], 0, 255)))
    am = Image.fromarray(np.uint8(alpha * 255))
    rs = np.array(im.resize((nw, nh), Image.BOX), float)
    ra = np.array(am.resize((nw, nh), Image.BOX), float) / 255
    col = rs / np.maximum(ra[..., None], 1e-3)
    return np.clip(col, 0, 255), ra


def kmeans_palette(px, k, iters=20, seed=0):
    rng = np.random.default_rng(seed)
    # inizializzazione: k-means++ semplice
    cen = [px[rng.integers(len(px))]]
    for _ in range(1, k):
        d = np.min(((px[:, None] - np.array(cen)[None]) ** 2).sum(-1), 1)
        cen.append(px[rng.choice(len(px), p=d / d.sum())])
    cen = np.array(cen, float)
    for _ in range(iters):
        lab = ((px[:, None] - cen[None]) ** 2).sum(-1).argmin(1)
        for j in range(k):
            sel = px[lab == j]
            if len(sel): cen[j] = sel.mean(0)
    pal = np.unique(to_md(cen), axis=0)
    return pal


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src"); ap.add_argument("out")
    ap.add_argument("--height", type=int, default=80)
    ap.add_argument("--ref", type=int, default=-1)
    ap.add_argument("--colors", type=int, default=15)
    ap.add_argument("--palette", default="")
    ap.add_argument("--mdpal", default="", help="palette fissa in livelli 0-7: 'r,g,b r,g,b ...' (il primo e' il contorno)")
    ap.add_argument("--frame", default="")
    ap.add_argument("--outline", type=int, default=1)
    a = ap.parse_args()

    src = np.array(Image.open(a.src).convert("RGB"), float)
    alpha = key_magenta(src)
    figs = figures(alpha)
    hs = [y1 - y0 for x0, y0, x1, y1 in figs]
    ref = a.ref if a.ref >= 0 else int(np.argmax(hs))
    scale = a.height / hs[ref]
    print("figure:", len(figs), "altezze:", hs, "scala %.4f" % scale)

    small = []
    for x0, y0, x1, y1 in figs:
        c, al = downscale(src[y0:y1, x0:x1], alpha[y0:y1, x0:x1], scale)
        small.append((c, al > 0.5))

    if a.mdpal:
        pal = np.array([[int(v) * 36 for v in t.split(",")] for t in a.mdpal.split()], float)
    elif a.palette:
        p = Image.open(a.palette)
        pal = np.array(p.getpalette()[3:48], float).reshape(15, 3)
    else:
        px = np.vstack([c[m] for c, m in small])
        pal = kmeans_palette(px, a.colors)
        # il colore piu' scuro diventa quello del contorno
        pal = pal[np.argsort(pal.sum(1))]
    pal = pal[:15]
    dark = 0 if a.mdpal else int(np.argmin(pal.sum(1)))

    fw = max(c.shape[1] for c, _ in small) + 2
    fh = max(c.shape[0] for c, _ in small) + 2
    if a.frame:
        fw, fh = (int(v) for v in a.frame.split("x"))
    sheet = np.zeros((fh, fw * len(small)), np.uint8)
    for i, (c, m) in enumerate(small):
        wgt = np.array([2.0, 4.0, 3.0])
        idx = ((((c[:, :, None] - pal[None, None]) ** 2) * wgt).sum(-1)).argmin(-1) + 1
        if a.outline:
            # pixel della figura che toccano lo sfondo -> colore del contorno
            pad = np.pad(m, 1)
            edge = m & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
            idx[edge] = dark + 1
        idx[~m] = 0
        h, w = idx.shape
        ox = i * fw + (fw - w) // 2
        oy = fh - 1 - h
        sheet[oy:oy + h, ox:ox + w] = idx
    im = Image.fromarray(sheet, "P")
    flat = [255, 0, 255] + [int(v) for v in pal.reshape(-1)]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(a.out, transparency=0)
    print("salvato", a.out, "frame %dx%d" % (fw, fh), "colori", len(pal))


if __name__ == "__main__":
    main()
