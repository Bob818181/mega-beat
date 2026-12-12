#!/usr/bin/env python3
"""Genera gli effetti semplici: ombra ellittica dei personaggi (32x8, colore 1 della palette dello sprite)."""
import os
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
yy, xx = np.mgrid[0:8, 0:32]
m = ((xx - 15.5) / 15.5) ** 2 + ((yy - 3.5) / 3.6) ** 2 <= 1
# retino a scacchiera sul bordo esterno: l'ombra sembra piu' morbida senza trasparenze
edge = ((xx - 15.5) / 15.5) ** 2 + ((yy - 3.5) / 3.6) ** 2 > 0.55
a = np.where(m & ~(edge & ((xx + yy) % 2 == 1)), 1, 0).astype(np.uint8)
im = Image.fromarray(a, "P")
im.putpalette([255, 0, 255, 36, 0, 36] + [0] * 762)
im.save(os.path.join(ROOT, "res", "effects", "shadow.png"), transparency=0)
print("res/effects/shadow.png")

# Scintilla d'impatto: 4 fotogrammi 32x32 (esplosione a stella che si apre e si dissolve).
# Colori della palette del protagonista: 15 bianco, 10 arancio, 6 pelle chiara (giallo caldo), 1 contorno.
N = 4
sheet = np.zeros((32, 32 * N), np.uint8)
yy, xx = np.mgrid[0:32, 0:32]
dx, dy = xx - 15.5, yy - 15.5
r = np.hypot(dx, dy)
ang = np.arctan2(dy, dx)
for f in range(N):
    spikes = 8
    rays = np.abs(np.cos(ang * spikes / 2 + f * 0.4)) ** 6        # raggi della stella
    radius = [6, 11, 14, 15][f]
    core = [5, 6, 4, 0][f]
    star = r < core + (radius - core) * rays
    ring = (r > radius - 3) & (r < radius) & (f >= 2)               # anello che si allarga
    img = np.zeros((32, 32), np.uint8)
    img[star] = 10
    img[star & (r < core + (radius - core) * rays * 0.6)] = 6
    img[star & (r < core * 0.9 + 2)] = 15
    if f >= 2:
        img[ring & ((xx + yy + f) % 2 == 0)] = 10
    if f == 3:
        img[(img > 0) & ((xx + yy) % 2 == 1)] = 0                   # si dissolve
    sheet[:, f * 32:(f + 1) * 32] = img
pal = [255, 0, 255, 36, 0, 36, 72, 36, 36, 108, 36, 36, 144, 72, 36, 180, 108, 72, 216, 144, 72,
       0, 36, 72, 36, 72, 108, 72, 108, 144, 252, 108, 36, 72, 72, 72, 108, 108, 108, 144, 144, 144,
       180, 180, 180, 252, 252, 252]
im = Image.fromarray(sheet, "P")
im.putpalette(pal + [0] * (768 - len(pal)))
im.save(os.path.join(ROOT, "res", "effects", "spark.png"), transparency=0)
print("res/effects/spark.png")
