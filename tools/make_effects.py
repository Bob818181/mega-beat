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
