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

## Prossima: Fase 3 – fondale provvisorio, protagonista, movimento e animazioni
