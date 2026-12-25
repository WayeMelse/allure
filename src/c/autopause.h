#ifndef AUTOPAUSE_H
#define AUTOPAUSE_H

#include <stdbool.h>
#include <stdint.h>

// Suspension automatique : la seance se fige quand le poignet ne bouge
// presque plus ET que le coeur baisse, puis repart toute seule.
// Seuils de depart, a ajuster avec de vraies seances.
#define AUTOPAUSE_STILL_SECONDS 20     // immobilite avant suspension
#define AUTOPAUSE_MOVE_SECONDS 3       // mouvement avant reprise
#define AUTOPAUSE_MOTION_MG 80         // agitation a partir de laquelle on bouge
#define AUTOPAUSE_DROP_BPM 10          // baisse demandee
#define AUTOPAUSE_RISE_BPM 8           // remontee qui fait reprendre
// La baisse doit etre rapide : un effort seulement plus leger, poignet
// immobile (elliptique, poignees fixes), ne doit pas suspendre la seance.
#define AUTOPAUSE_WINDOW_SECONDS 60

#define AUTOPAUSE_MOTION_UNKNOWN (-1)

typedef enum {
  AUTOPAUSE_NONE = 0,
  AUTOPAUSE_SUSPEND,
  AUTOPAUSE_RESUME
} AutoPauseEvent;

typedef struct {
  bool suspended;
  int still_seconds;
  int move_seconds;
  int rise_seconds;
  int smooth_x16;  // FC lissee x16, 0 = pas encore de mesure
  int low_bpm;     // plus basse FC lissee pendant la suspension
  uint8_t history[AUTOPAUSE_WINDOW_SECONDS];  // FC lissee depuis l'arret
  int history_count;
  int history_next;
} AutoPause;

void autopause_reset(AutoPause *a);

// Agitation d'une seconde de mesures, en milli-g : somme des ecarts moyens
// des trois axes. La gravite (constante) ne compte pas.
int autopause_motion_mg(const int16_t *x, const int16_t *y, const int16_t *z,
                        int count);

// A appeler chaque seconde. motion_mg : AUTOPAUSE_MOTION_UNKNOWN si la mesure
// manque ou est faussee par le vibreur. bpm : 0 si le capteur ne donne rien.
AutoPauseEvent autopause_tick(AutoPause *a, int motion_mg, int bpm);

#endif
