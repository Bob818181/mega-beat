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

## Fase 4 – Nemico, combattimento, collisioni, salute ✅ (12/12/2026)
- **Nemico** (`enemy.c`), macchina a stati IDLE / APPROACH / ATTACK / HURT / KNOCKDOWN / DOWN / RISE / DEAD:
  - si porta accanto al protagonista dal proprio lato (cambia lato se non c'e' spazio sullo schermo);
    con due nemici si sfalsano in profondita' e attaccano da lati opposti;
  - attacco telegrafato (12 frame di carica), pausa casuale tra un attacco e l'altro;
  - colpito: stordimento e piccola spinta; atterrato da calcio, calcio volante, 4 colpi di fila o salute finita;
  - a terra invulnerabile, si rialza e se il protagonista e' addosso attacca subito (attacco al risveglio);
  - sconfitto: lampeggia e sparisce (+500 punti).
  - **PROVVISORIO**: corpo del protagonista ricolorato con una palette diversa (PAL3) finche' non arriva il design.
- **Combattimento** (`combat.c`): tabella degli attacchi con frame attivi, hitbox, danno e atterramento;
  hurtbox del corpo separata (28x88); collisione in x, altezza z e profondita' y (tolleranza 10 px);
  un colpo per attacco; fermo immagine di 4-6 frame all'impatto; scintilla animata nel punto di contatto;
  punteggio (10 per punto di danno, 500 per nemico).
- **Protagonista**: combo B -> B -> B (pugno, secondo pugno, calcio che atterra) che prosegue solo se il colpo
  precedente va a segno; calcio volante; danno con 60 frame di invulnerabilita' (lampeggio); KO con sbalzo,
  3 vite, ricomparsa con 2 secondi di invulnerabilita'.
- **Partita** (`game.c`): 3 incontri (1, 1, 2 nemici) con telecamera bloccata finche' non sono sconfitti;
  vittoria ("STRADA LIBERA!") o game over, poi START per ricominciare.
- **HUD** (`hud.c`, piano window 3 righe): nome e vite, barra della salute, punteggio, nome e barra del nemico
  colpito per ultimo. Messaggi di fine partita a schermo intero.
- **Audio**: colpo (rumore bianco PSG, piu' grave per i colpi forti), colpo a vuoto, salto.
- VRAM: fondale 772 tile + HUD 3, sprite 640 tile (protagonista, 2 nemici, ombre, 2 scintille); controllo
  all'avvio che le aree non si sovrappongano.
- Strumenti: `tools/bot.py` (giocatore automatico che legge la RAM), `mdshot.py --poke` (scrive in RAM a ogni
  frame; usato per `debugNoEnemies` nei test di movimento).
- Test (`make test`), **eseguiti: 26 su 26 superati**. Nuovi: il bot vince (24 colpi, 3660 punti, salute 84/100),
  combo B-B-B fino al calcio (4 volte), i nemici fanno danno, senza difendersi arriva il game over
  (frame 3868), invulnerabilita' (minimo 65 frame tra due danni). Modificato: B-B a vuoto non prosegue la combo.

## Fase 5 (in corso) – grafica definitiva
### Primi fogli da Nano Banana
- Protagonista: **camminata definitiva**, 6 frame (`source/hero_walk.jpg`), 7 frame di gioco ciascuno, in ciclo.
- Nemico (scaricatore di porto): design in `res/enemies/source/enemy_design.jpg`, foglio proprio
  `res/enemies/enemy.json` → `enemy.png` + `enemy_anims.h`, alto 100 px, frame 96x104.
  Palette di 15 colori fatta a mano dai colori misurati sul design (gilet arancione, strisce argento,
  canotta, pelle, barba e berretto scuri). Il codice carica la palette dalla risorsa in PAL3.
  La vecchia ricolorazione del protagonista è stata rimossa. PROVVISORIO: tutte le animazioni del nemico
  usano la posa di guardia finché non arrivano i fogli.
- `build_sprites.py`:
  - punto d'appoggio orizzontale sul baricentro del busto (25-55% dell'altezza), così la camminata non
    "balla" quando i piedi si allargano;
  - `height` per animazione (scala del singolo foglio);
  - `anchor` ("torso" o "feet") e `dx` facoltativi.
- Test: `make test` **26/26** (eseguiti), bot invariato (vince al frame 1844, 3660 punti).
- Da sistemare: i guanti del protagonista escono marroni invece che neri.

## Prossima: resto della Fase 5 – grafica definitiva, effetti sonori e musica
In attesa da Nano Banana: le altre animazioni del protagonista (guardia, pugni, calcio, salto, colpito, KO),
le animazioni del nemico, il fondale della strada notturna.
