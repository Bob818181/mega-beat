# Avanzamento

## Fase 1 – Analisi dell'ambiente ✅ (12/12/2026)
- Sistema: Ubuntu 24.04.5 x86_64, 4 core, 15 GB RAM.
- Già presenti: SGDK 2.12 compilato per Linux, GCC m68k 13.3 con wrapper, Java 21, rescomp e strumenti SGDK,
  Genesis Plus GX (libretro, senza finestra), Python con numpy/Pillow, Blender 4.0, Xvfb.
- Mancante e installato: BlastEm 0.6.3 (apt). Non disponibile: Aseprite (si usano PNG indicizzati).
- ROM di prova compilata e avviata su Genesis Plus GX.
- Problema trovato: l'intestazione standard di SGDK dichiara 1 MB e ha checksum errato → corretto in fase 2.

## Fase 2 – Progetto e ROM minima ✅ (12/12/2026)
- Struttura `MEGA_BEAT/` con src, res (player, enemies, backgrounds, effects, audio), tools, docs, build, rom.
- Makefile su SGDK (`make`, `make debug`, `make test`, `make clean`); file intermedi in `build/`.
- Moduli: main, game, input, player, enemy, combat, collision, camera, animation, audio, hud + `entity.h`
  (spazio x / profondità y / altezza z), `defs.h` (virgola fissa 28.4).
  Già funzionanti: input, collision (box con tolleranza di profondità), camera, animation, audio (PSG).
  Da riempire: player (fase 3), enemy e combat (fase 4).
- Schermata di verifica: testo, contatore dei frame, tasti premuti, barra di 16 colori della palette 1,
  bip PSG con A/B/C.
- `tools/fix_header.py`: fine ROM e checksum corretti dopo `sizebnd`.
- Test (`make test`), **eseguiti: 11 su 11 superati**:
  intestazione SEGA, fine ROM, checksum, dimensione; Genesis Plus GX: esecuzione, inizializzazione
  (`gameBootOk = B007` letto in RAM), avanzamento (270 frame di gioco su 300 dell'emulatore: i primi ~30
  sono l'avvio di SGDK), immagine 320x224, schermata disegnata, lettura del joypad (B premuto ai frame
  200-210); BlastEm: schermata disegnata.
- Compilazione release e debug senza errori né avvisi.

## Fase 3 – Fondale provvisorio, protagonista, movimento ✅ (12/12/2026)
- Design del protagonista generato dall'utente con Nano Banana (`res/player/source/hero_design.jpg`),
  approvato. Scala scelta: **96 px** di altezza (frame 96x104).
- Pipeline degli sprite:
  - `tools/sprite_convert.py`: scontorno del magenta, individuazione delle figure, riduzione con media
    pesata sull'alpha, palette fissa sui livelli del Mega Drive, contorno scuro di 1 px.
  - `tools/build_sprites.py` + `res/player/hero.json`: foglio con una riga per animazione, scala comune,
    piedi allineati, header C con costanti e durate (`res/player/hero_anims.h`).
  - Palette del protagonista da 15 colori progettata a mano per materiale (quella automatica rendeva verde la giacca).
- **Provvisorio**: tutte le 9 animazioni usano la posa di guardia del design finche' non arrivano i fogli.
- Fondale provvisorio: scena disegnata 320x224 ripetuta 4 volte (1280 px), ridotta a 2 palette da 15 colori
  per tile con `tools/bg_convert.py` (772 tile), mappa SGDK con scorrimento.
- Codice: `level.c` (nuovo), `player.c` con macchina a stati IDLE/WALK/PUNCH1/PUNCH2/KICK/JUMP/HURT/KO,
  8 direzioni (1,5 px/frame orizzontale, 0,875 verticale), salto con gravita' e ombra a terra, calcio volante,
  combo di due pugni, invulnerabilita' con lampeggio, limiti del pavimento e dello schermo,
  ordinamento per profondita' (`SPR_setDepth(-y)`), telecamera che segue senza tornare indietro,
  effetti PSG per colpo a vuoto e salto.
- Corretto `tools/mdshot.py`: i tasti A/B/C erano quelli di RetroArch, non del Mega Drive (verificato in RAM).
- Bug corretto: larghezza del livello calcolata in tile invece che in blocchi da 128 px (telecamera ferma).
- Test (`make test`), **eseguiti: 20 su 20 superati**: intestazione (4), avvio e avanzamento, poi una partita
  scriptata letta dalla RAM: fermo, camminata a destra (90 px in 60 frame), giro a sinistra, diagonale,
  limite del pavimento (y=132), salto (z=43 in aria, poi atterraggio), pugno, combo B-B, calcio,
  telecamera (cameraX=480 con l'eroe a 140 px sullo schermo), schermata; BlastEm: schermata disegnata.

## Prossima: Fase 4 – nemico, combattimento, collisioni, salute
In attesa: fogli delle animazioni del protagonista e design del nemico (Nano Banana).
