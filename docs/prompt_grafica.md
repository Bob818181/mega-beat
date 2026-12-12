# Prompt per Nano Banana (Gemini) – grafica di MEGA BEAT

Regole comuni: sfondo magenta pieno (#FF00FF), nessun magenta sul personaggio, personaggio intero, nessun testo.
Le immagini vanno in `res/player/source/` (o `res/enemies/source/`) e si registrano nel JSON del personaggio.

## Modello per le animazioni (allegare il design come riferimento)
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions), create a sprite sheet for a 16-bit Sega Mega Drive beat 'em up.
ANIMATION: <...>
Layout: one horizontal row of frames, equally spaced, every frame the same size, character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Feet always on the same horizontal baseline (except when airborne). Same scale in every frame. Full body visible, nothing cropped.
Style: crisp hand-placed pixel art, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Plain flat solid magenta background (#FF00FF), no ground shadow, no motion blur, no effects, no text, no frame numbers.
```
Animazioni del protagonista: idle 4, walk 6, jab 3, combo punch 3, front kick 4, jump 3, flying kick 2, hit 2, knockdown 4.
Nemico (dock worker con gilet arancione, berretto, barba, catena): design, poi idle 4, walk 6, punch 3, hit 2, knockdown 4.
