# MEGA BEAT - risorse (compilate da rescomp)
# Protagonista: tools/build_sprites.py res/player/hero.json  (sprite 96x104, 12x13 tile)
SPRITE   spr_hero     "player/hero.png"      12 13  NONE 0 NONE BALANCED
# Nemico: tools/build_sprites.py res/enemies/enemy.json (96x104, palette propria in PAL3)
SPRITE   spr_enemy    "enemies/enemy.png"    12 13  NONE 0 NONE BALANCED
SPRITE   spr_shadow   "effects/shadow.png"   4 1    NONE 0

# Fondale PROVVISORIO (fase 3): tools/bg_convert.py, 2 palette (indici 0-15 PAL0, 16-31 PAL1)
TILESET  ts_bg        "backgrounds/provvisorio.png"  BEST ALL
MAP      map_bg       "backgrounds/provvisorio.png"  ts_bg BEST 0
PALETTE  pal_bg       "backgrounds/provvisorio.png"

# Effetti: tools/make_effects.py (palette del protagonista, PAL2)
SPRITE   spr_spark    "effects/spark.png"    4 4    NONE 0
