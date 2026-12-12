# Prompt per Nano Banana (Gemini) – grafica di MEGA BEAT

Regole comuni: sfondo magenta pieno (#FF00FF), nessun magenta sul personaggio, personaggio intero, nessun testo.
Un foglio per immagine. Le immagini vanno in `res/player/source/` (o `res/enemies/source/`) e si registrano
nel JSON del personaggio.

## Immagini da allegare
| Riferimento | File nel progetto | Per |
|---|---|---|
| **A** – design del protagonista (3 pose) | `res/player/source/hero_design.jpg` | tutti i fogli del protagonista |
| **B** – camminata del protagonista (6 frame) | `res/player/source/hero_walk.jpg` | tutti i fogli del protagonista (scala e stile) |
| **C** – design del nemico (3 pose) | `res/enemies/source/enemy_design.jpg` | tutti i fogli del nemico |

Se un foglio esce con il personaggio diverso (viso, colori, vestiti), rigenerarlo: la coerenza conta più della posa.
Se Nano Banana sbaglia il numero di frame, chiederlo di nuovo con "exactly N frames".

## Parte fissa (da copiare in coda a ogni prompt)
```
Layout: exactly N frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Feet on the same horizontal baseline in every frame unless the animation is airborne. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```
(Nei prompt qui sotto la parte fissa è già inclusa, con N giusto.)

---

## Protagonista – allegare A + B

### 1. Guardia (idle) – 4 frame → `hero_idle.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: fighting idle stance, breathing loop. Fists up in guard in front of the face, knees slightly bent, feet apart (front foot forward). Frame 1 neutral, frame 2 shoulders and fists slightly lower, frame 3 lowest point (chest down 2-3 pixels), frame 4 rising back. Very subtle movement, feet never move.
Layout: exactly 4 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 2. Pugno 1 (jab) – 3 frame → `hero_jab.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: fast jab with the front (left) fist. Frame 1 anticipation: guard, shoulder pulled back slightly. Frame 2 full extension: front arm completely straight forward at face height, torso rotated into the punch, rear fist protecting the chin. Frame 3 recovery: arm coming back halfway to guard. Feet stay planted.
Layout: exactly 3 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 3. Pugno 2 (diretto) – 3 frame → `hero_cross.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: powerful straight cross with the rear (right) fist. Frame 1 wind-up: hips and shoulders twisted back, rear fist cocked at the chin. Frame 2 full extension: rear arm straight forward at chest/face height, hips and shoulders fully rotated, rear heel lifted, body leaning forward. Frame 3 recovery toward guard. Feet stay in place.
Layout: exactly 3 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 4. Calcio – 4 frame → `hero_kick.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: strong front kick (push kick) with the rear leg, finisher of a combo. Frame 1 chamber: knee raised high to the chest, arms in guard. Frame 2 extension: leg fully straight forward at stomach height, sole of the shoe toward the enemy, torso leaning back for balance. Frame 3 hold of the extension slightly lower. Frame 4 recovery: knee bent coming down, back toward guard. Supporting foot stays on the baseline.
Layout: exactly 4 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Supporting foot on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 5. Salto – 3 frame → `hero_jump.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: vertical jump. Frame 1 crouch before take-off: knees deeply bent, arms down and back. Frame 2 rising in the air: body stretched, legs tucked slightly, fists up. Frame 3 airborne peak / falling: knees tucked up toward the chest, arms in guard. Draw all three at the same size; the airborne frames simply have the feet off the baseline.
Layout: exactly 3 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 6. Calcio volante – 2 frame → `hero_flykick.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: flying jump kick, fully airborne. Frame 1 chamber in the air: both knees tucked, body leaning forward. Frame 2 full flying kick: front leg straight forward and slightly downward, rear leg tucked under, arms back for balance, body almost horizontal and diagonal. Both frames in the air.
Layout: exactly 2 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 7. Colpito – 2 frame → `hero_hit.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: getting hit in the face. Frame 1 impact: head snapped back, eyes shut, grimace of pain, torso bent backward, arms thrown open. Frame 2 staggering: hunched forward, one hand to the stomach, knees bent. Feet stay on the ground.
Layout: exactly 2 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference images. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 8. KO (va a terra) – 4 frame → `hero_ko.jpg`
```
Using the attached character as the exact reference (same face, hair, clothes, colors, proportions; same scale as the walk sheet), create a sprite sheet.
ANIMATION: knocked down by a heavy blow, falling backward (to the LEFT, away from the attacker). Frame 1 launched: body tilted far back, feet leaving the ground, arms flung. Frame 2 falling: body almost horizontal in the air. Frame 3 hitting the ground: back on the ground, legs bouncing up. Frame 4 lying flat on the back on the ground, motionless, head to the left. The lying frames are wide and low: keep them at the same scale as the standing character.
Layout: exactly 4 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character facing RIGHT (head toward the left when lying), side view. Same scale in every frame, identical to the reference images. Ground contact on the same horizontal baseline. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

---

## Nemico (scaricatore di porto) – allegare C

Inizio comune: `Using the attached character as the exact reference (same bearded face, black beanie, orange high-visibility vest with silver reflective stripes, white tank top, dark work pants, boots, chain wrapped around the forearm, same colors and bulky proportions), create a sprite sheet.`

### 9. Guardia – 4 frame → `enemy_idle.jpg`
```
Using the attached character as the exact reference (same bearded face, black beanie, orange high-visibility vest with silver reflective stripes, white tank top, dark work pants, boots, chain wrapped around the forearm, same colors and bulky proportions), create a sprite sheet.
ANIMATION: heavy brawler idle stance, breathing loop, like the fight stance in the reference. Fists raised low, shoulders hunched, menacing. Frame 1 neutral, frame 2 shoulders slightly lower, frame 3 lowest (chest down 2-3 pixels), frame 4 rising back. Feet never move.
Layout: exactly 4 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference image. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 10. Camminata – 6 frame → `enemy_walk.jpg`
```
Using the attached character as the exact reference (same bearded face, black beanie, orange high-visibility vest with silver reflective stripes, white tank top, dark work pants, boots, chain wrapped around the forearm, same colors and bulky proportions), create a sprite sheet.
ANIMATION: heavy, slow, aggressive walk cycle toward the player, fists half raised, shoulders swaying. 6 frames forming a seamless loop: contact (right foot forward), down, passing, contact (left foot forward), down, passing.
Layout: exactly 6 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference image. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 11. Pugno – 3 frame → `enemy_punch.jpg`
```
Using the attached character as the exact reference (same bearded face, black beanie, orange high-visibility vest with silver reflective stripes, white tank top, dark work pants, boots, chain wrapped around the forearm, same colors and bulky proportions), create a sprite sheet.
ANIMATION: slow, heavy haymaker punch with the chained arm. Frame 1 big wind-up: arm pulled far back behind the shoulder, body twisted, clearly telegraphed. Frame 2 full extension: arm straight forward at face height, whole body weight thrown forward. Frame 3 recovery: arm dropping, body off balance.
Layout: exactly 3 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference image. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 12. Colpito – 2 frame → `enemy_hit.jpg`
```
Using the attached character as the exact reference (same bearded face, black beanie, orange high-visibility vest with silver reflective stripes, white tank top, dark work pants, boots, chain wrapped around the forearm, same colors and bulky proportions), create a sprite sheet.
ANIMATION: getting hit. Frame 1 impact to the face: head snapped back, eyes shut, mouth open in pain, arms flung open. Frame 2 hunched forward clutching the stomach, knees bent. Feet stay on the ground.
Layout: exactly 2 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character always facing RIGHT, side view with a slight 3/4 turn of the torso toward the viewer. Same scale in every frame, identical to the reference image. Feet on the same horizontal baseline in every frame. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```

### 13. KO (va a terra) – 4 frame → `enemy_ko.jpg`
```
Using the attached character as the exact reference (same bearded face, black beanie, orange high-visibility vest with silver reflective stripes, white tank top, dark work pants, boots, chain wrapped around the forearm, same colors and bulky proportions), create a sprite sheet.
ANIMATION: knocked down by a heavy blow, falling backward (to the LEFT, away from the attacker). Frame 1 launched: body tilted far back, feet leaving the ground. Frame 2 falling: body almost horizontal in the air. Frame 3 crashing on the ground: back hits the ground, legs bouncing up. Frame 4 lying flat on the back, motionless, head to the left. Keep the lying frames at the same scale as the standing character.
Layout: exactly 4 frames in ONE horizontal row, equally spaced with clear magenta gaps between them (frames must not touch or overlap), character facing RIGHT (head toward the left when lying), side view. Same scale in every frame, identical to the reference image. Ground contact on the same horizontal baseline. Full body visible, nothing cropped.
Style: identical to the reference: crisp hand-placed 16-bit pixel art for a Sega Mega Drive beat 'em up, bold dark outlines, about 15 colors, cel shading, light from the top-left, smooth readable motion between frames.
Background: plain flat solid magenta (#FF00FF). No ground shadow, no motion blur, no speed lines, no impact effects, no text, no frame numbers.
```
