#!/usr/bin/env python3
"""Converte un fondale RGB in un PNG indicizzato adatto al Mega Drive.

- colori portati sui livelli hardware (0,36,...,252 per canale)
- NPAL palette da 15 colori (+ trasparente); ogni tile 8x8 usa una sola palette
- uscita: PNG 8 bit, indici 16*p + 1..15 per la palette p, indice 0 = trasparente
- opzionale --repeat N: ripete l'immagine N volte in orizzontale
Uso: bg_convert.py IN.png OUT.png [--npal 2] [--repeat 1] [--key r,g,b]
"""
import argparse
import numpy as np
from PIL import Image


def snap(c):
    return np.clip(np.round(np.asarray(c, float) / 36.0), 0, 7) * 36


def fit(tiles, npal, ncol=15, iters=10, seed=0):
    """tiles: (N, 64, 3). Restituisce palette (npal, ncol, 3) e assegnazione per tile."""
    rng = np.random.default_rng(seed)
    # palette iniziali: tile ordinati per tinta media e divisi in gruppi
    mean = tiles.mean(1)
    hue = np.arctan2(mean[:, 2] - mean[:, 1], mean[:, 0] - mean[:, 1])
    order = np.argsort(hue)
    lab = np.zeros(len(tiles), int)
    for p, chunk in enumerate(np.array_split(order, npal)):
        lab[chunk] = p
    pals = np.zeros((npal, ncol, 3))
    for it in range(iters):
        for p in range(npal):
            px = tiles[lab == p].reshape(-1, 3)
            if not len(px):
                px = tiles.reshape(-1, 3)
            u, cnt = np.unique(px, axis=0, return_counts=True)
            # k-means pesato; i colori rari ma lontani (accenti) entrano grazie all'inizializzazione ++
            cen = [u[np.argmax(cnt)]]
            for _ in range(1, ncol):
                d = np.min(((u[:, None] - np.array(cen)[None]) ** 2).sum(-1), 1) * np.sqrt(cnt)
                if d.sum() == 0: cen.append(u[0]); continue
                cen.append(u[np.argmax(d)] if it == 0 else u[rng.choice(len(u), p=d / d.sum())])
            cen = np.array(cen, float)
            for _ in range(8):
                k = ((u[:, None] - cen[None]) ** 2).sum(-1).argmin(1)
                for j in range(ncol):
                    m = k == j
                    if m.any(): cen[j] = (u[m] * cnt[m, None]).sum(0) / cnt[m].sum()
            pals[p] = snap(cen)
        err = np.stack([((tiles[:, :, None] - pals[p][None, None]) ** 2).sum(-1).min(-1).sum(-1) for p in range(npal)])
        lab = err.argmin(0)
    return pals, lab


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src"); ap.add_argument("out")
    ap.add_argument("--npal", type=int, default=2)
    ap.add_argument("--repeat", type=int, default=1)
    ap.add_argument("--key", default="", help="colore r,g,b da rendere trasparente")
    ap.add_argument("--preview", default="")
    a = ap.parse_args()
    img = np.array(Image.open(a.src).convert("RGB"), float)
    H, W, _ = img.shape
    assert H % 8 == 0 and W % 8 == 0, "dimensioni non multiple di 8"
    trans = np.zeros((H, W), bool)
    if a.key:
        k = np.array([float(v) for v in a.key.split(",")])
        trans = (np.abs(img - k).sum(-1) < 8)
    q = snap(img)
    tiles = q.reshape(H // 8, 8, W // 8, 8, 3).transpose(0, 2, 1, 3, 4).reshape(-1, 64, 3)
    tmask = trans.reshape(H // 8, 8, W // 8, 8).transpose(0, 2, 1, 3).reshape(-1, 64)
    opaque = tiles[~tmask.all(1)]
    pals, _ = fit(opaque, a.npal)
    out = np.zeros((H // 8 * W // 8, 64), np.uint8)
    rgb = np.zeros_like(tiles)
    for i, t in enumerate(tiles):
        best = None
        for p in range(a.npal):
            d = ((t[:, None] - pals[p][None]) ** 2).sum(-1)
            idx = d.argmin(1); e = d.min(1)[~tmask[i]].sum()
            if best is None or e < best[0]: best = (e, p, idx)
        _, p, idx = best
        out[i] = 16 * p + 1 + idx
        out[i][tmask[i]] = 0
        rgb[i] = pals[p][idx]
    out = out.reshape(H // 8, W // 8, 8, 8).transpose(0, 2, 1, 3).reshape(H, W)
    if a.repeat > 1:
        out = np.tile(out, (1, a.repeat))
    im = Image.fromarray(out, "P")
    flat = []
    for p in range(a.npal):
        flat += [255, 0, 255] + [int(v) for v in pals[p].reshape(-1)]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(a.out, transparency=0)
    t = out.reshape(H // 8, 8, -1, 8).transpose(0, 2, 1, 3).reshape(-1, 8, 8)
    uniq = {min(x.tobytes(), x[:, ::-1].tobytes()) for x in t}
    err = np.abs(rgb.reshape(H // 8, W // 8, 8, 8, 3).transpose(0, 2, 1, 3, 4).reshape(H, W, 3) - img).mean()
    print("%s: %dx%d, %d tile unici, errore medio %.1f" % (a.out, out.shape[1], out.shape[0], len(uniq), err))
    if a.preview:
        Image.fromarray(np.uint8(rgb.reshape(H // 8, W // 8, 8, 8, 3).transpose(0, 2, 1, 3, 4).reshape(H, W, 3))).save(a.preview)


if __name__ == "__main__":
    main()
