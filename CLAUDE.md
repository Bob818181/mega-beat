# MEGA BEAT – istruzioni per lavorare sul progetto

Beat 'em up originale per Sega Mega Drive / Genesis, in C con SGDK 2.12. Prototipo: un protagonista,
un nemico, una strada notturna. L'utente scrive in italiano: rispondere e commentare in italiano.

## Compilare e testare
- `make` → `rom/megabeat.bin` (release); `make debug` → `rom/megabeat_debug.bin`; `make clean`.
- `make test` → compila ed esegue `tools/test_rom.py`: intestazione, avvio su Genesis Plus GX
  (lettura della RAM tramite `build/release/symbol.txt`) e su BlastEm (Xvfb). Schermate in `build/test/`.
- `python3 tools/mdshot.py ROM PREFIX F1,F2 --input "da-a:TASTI;..." [--ram file]` esegue la ROM senza
  finestra e salva schermate (tasti: U D L R A B C S X Y Z). RAM: indirizzo & 0xFFFF, byte scambiati (addr ^ 1).
- `tools/blastem_shot.sh ROM OUT.png [secondi]` schermata da BlastEm.
- SGDK scrive in `out/`, che è un collegamento a `build/` creato dal Makefile.

## Toolchain (Linux, senza i binari Windows di SGDK)
- SGDK in `/home/user/sgdk`, compilatore `m68k-linux-gnu-gcc` 13 tramite `/opt/sgdk-bin/m68k-sgdk-gcc`.
- Il wrapper DEVE passare `-mstrict-align -fno-store-merging -fno-pie`: senza `-fno-store-merging` GCC unisce
  scritture di byte adiacenti in `clr.w` su indirizzi dispari → Address Error sul 68000.
- L'intestazione standard di SGDK ha fine ROM e checksum sbagliati: li corregge `tools/fix_header.py`.
- Variabili lette dai test: dichiararle `volatile` e `__attribute__((used))`, altrimenti LTO le elimina.
- Reinstallazione da zero: vedi `docs/ambiente.md`.

## Regole del progetto (dall'utente)
- Tutto originale: niente personaggi, sprite, fondali, musiche o risorse di altri giochi (SoR/Final Fight
  solo come riferimento di qualità). Nessuna ROM commerciale nel repository.
- Rispettare i limiti hardware: 320x224 H40, 4 palette da 16 colori (indice 0 trasparente), 80 sprite,
  20 sprite per riga, VRAM 64 KB, DMA nel VBlank, YM2612 + PSG.
- Codice in moduli separati (vedi sotto); macchine a stati per protagonista e nemici.
- Grafica: priorità assoluta, niente rettangoli come grafica definitiva, animazioni curate.
- Lavoro a fasi; dopo ogni fase: compilare, `make test`, correggere, aggiornare `docs/progress.md`, spiegare.
- Non dichiarare mai superato un test non eseguito.
- Non installare software senza verificare cosa c'è; non sovrascrivere file senza guardarli.

## Architettura (src/)
| Modulo | Compito |
|---|---|
| main.c | inizializzazione hardware, ciclo per frame |
| game.c | macchina a stati del gioco (test, titolo, partita) |
| input.c | joypad: held / pressed / released |
| player.c | protagonista: stati, movimento 8 direzioni, attacchi |
| enemy.c | nemici CPU: stati, avvicinamento, attacco, reazioni |
| combat.c | attacchi, danni, combo, invulnerabilità, punteggio |
| collision.c | hitbox/hurtbox nello spazio x / profondità y / altezza z |
| camera.c | telecamera e scorrimento dei piani |
| animation.c | animazioni da tabelle (durate per fotogramma) |
| audio.c | effetti PSG, musica YM2612 (XGM2) |
| hud.c | barre della salute, punteggio (piano window) |

Spazio di gioco (`entity.h`): `x` orizzontale, `y` profondità = riga dei piedi sullo schermo,
`z` altezza da terra. Sprite disegnato a (x, y − z) con il punto d'appoggio ai piedi; ombra a (x, y);
ordine di disegno per `y`. Posizioni in virgola fissa 28.4 (`FP()`, `FP_INT()`).

## Risorse (res/)
`player/`, `enemies/`, `backgrounds/`, `effects/`, `audio/`: sorgenti PNG indicizzati e audio.
Gli strumenti di conversione stanno in `tools/`.
