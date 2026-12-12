# MEGA BEAT

Beat 'em up a scorrimento originale per **Sega Mega Drive / Genesis**, scritto in C con **SGDK**.
Gira sull'hardware originale e sugli emulatori (testato con Genesis Plus GX e BlastEm).

Stato: **fase 4** – protagonista, nemico e combattimento giocabili; grafica in parte provvisoria. Dettagli in [docs/progress.md](docs/progress.md).

## Comandi
Croce = muoversi (8 direzioni) · B = pugno (B-B-B combo) · A = calcio · C = salto (A/B in aria = calcio volante) · START = ricomincia a fine partita

## Compilare
Serve SGDK 2.12 con un compilatore m68k (vedi [docs/ambiente.md](docs/ambiente.md)).
```
make          # ROM in rom/megabeat.bin
make test     # test automatici su Genesis Plus GX e BlastEm
```

## Struttura
```
src/      codice C (moduli: game, player, enemy, combat, collision, camera, animation, audio, hud, input)
res/      risorse grafiche e audio (player, enemies, backgrounds, effects, audio)
tools/    conversione risorse, correzione intestazione ROM, test automatici
docs/     documentazione e avanzamento
build/    file intermedi (non salvati in git)
rom/      ROM compilata
```

Tutto il materiale è originale.
