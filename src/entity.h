/* MEGA BEAT - entita' di gioco (protagonista e nemici)
 *
 * Spazio di un beat 'em up:
 *   x  = orizzontale (pixel del livello, virgola fissa)
 *   y  = profondita' sul pavimento: e' la riga dello schermo dove stanno i piedi
 *   z  = altezza da terra (salto, cadute); 0 = a terra, positivo = in aria
 * Lo sprite si disegna a (x, y - z) con il punto di appoggio ai piedi; l'ombra resta a (x, y).
 * L'ordine di disegno segue y: chi ha y maggiore e' piu' vicino e sta davanti.
 */
#ifndef ENTITY_H
#define ENTITY_H

#include "defs.h"

/* Rettangolo di collisione relativo al punto d'appoggio, orientato a destra
 * (con facing = -1 viene specchiato). dx/dz = angolo in basso a sinistra, w/h = misure. */
typedef struct {
    s8 dx;
    s8 dz;
    u8 w;
    u8 h;
} HitBox;

typedef enum { ENT_NONE = 0, ENT_PLAYER, ENT_ENEMY } EntityKind;

typedef struct Entity {
    u8 kind;            /* EntityKind */
    u8 state;           /* stato della macchina a stati del modulo che la possiede */
    u16 stateTime;      /* frame trascorsi nello stato */
    fix32p x, y, z;
    fix32p vx, vy, vz;
    s8 facing;          /* +1 destra, -1 sinistra */
    s16 hp, maxHp;
    u8 invul;           /* frame di invulnerabilita' rimasti */
    u8 anim;            /* animazione corrente */
    u8 frame;           /* fotogramma corrente */
    u8 frameTime;       /* frame trascorsi nel fotogramma */
    Sprite* spr;
    Sprite* shadow;
    /* campi aggiunti in fondo: gli offset sopra sono usati da tools/test_rom.py */
    u8 attack;          /* attacco in corso (ATK_*), ATK_NONE se nessuno */
    u8 hitDone;         /* l'attacco in corso ha gia' colpito (un colpo per attacco) */
    s16 timer;          /* timer generico (IA, stordimento, a terra) */
    u8 active;          /* entita' in uso */
    u8 combo;           /* colpi incassati di fila (per il nemico) */
} Entity;

#endif
