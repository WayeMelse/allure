#ifndef AUTOPAUSE_H
#define AUTOPAUSE_H

#include <stdbool.h>
#include <stdint.h>

// Suspension automatique : la seance se fige quand on s'arrete, puis repart
// toute seule. Deux facons de reconnaitre l'arret, selon l'activite :
// - marche et course (AUTOPAUSE_MODE_STEPS) : plus aucun pas et poignet calme ;
// - entrainement (AUTOPAUSE_MODE_HEART) : poignet calme et coeur qui baisse,
//   ou coeur reste en zone bleue apres en etre sorti.
// Seuils de depart, a ajuster avec de vraies seances.
#define AUTOPAUSE_STILL_SECONDS 20     // immobilite avant suspension (coeur)
#define AUTOPAUSE_NO_STEP_SECONDS 15   // sans pas avant suspension (marche)
#define AUTOPAUSE_BLUE_SECONDS 60      // en zone bleue avant suspension
#define AUTOPAUSE_MOVE_SECONDS 3       // mouvement avant reprise
#define AUTOPAUSE_MOTION_MG 80         // agitation a partir de laquelle on bouge
#define AUTOPAUSE_DROP_BPM 10          // baisse demandee
#define AUTOPAUSE_RISE_BPM 8           // remontee qui fait reprendre
// La baisse doit etre rapide : un effort seulement plus leger, poignet
// immobile (elliptique, poignees fixes), ne doit pas suspendre la seance.
#define AUTOPAUSE_WINDOW_SECONDS 60

#define AUTOPAUSE_MOTION_UNKNOWN (-1)
#define AUTOPAUSE_STEPS_UNKNOWN (-1)
#define AUTOPAUSE_ZONE_UNKNOWN (-1)

typedef enum {
  AUTOPAUSE_MODE_HEART = 0,
  AUTOPAUSE_MODE_STEPS
} AutoPauseMode;

typedef enum {
  AUTOPAUSE_NONE = 0,
  AUTOPAUSE_SUSPEND,
  AUTOPAUSE_RESUME
} AutoPauseEvent;

// Mesures d'une seconde.
typedef struct {
  int motion_mg;  // AUTOPAUSE_MOTION_UNKNOWN si absente ou faussee (vibreur)
  int bpm;        // 0 si le capteur ne donne rien
  int zone;       // zone de FC 0 (bleue) a 4, ou AUTOPAUSE_ZONE_UNKNOWN
  int steps;      // pas cumules, ou AUTOPAUSE_STEPS_UNKNOWN
} AutoPauseInput;

typedef struct {
  bool suspended;
  bool left_blue;  // sorti de la zone bleue depuis le debut de la seance
  int still_seconds;
  int move_seconds;
  int rise_seconds;
  int blue_seconds;
  int no_step_seconds;
  int last_steps;
  int smooth_x16;  // FC lissee x16, 0 = pas encore de mesure
  int low_bpm;     // plus basse FC lissee pendant la suspension
  // FC lissee des dernieres secondes. Un geste ne l'efface pas : le pic
  // d'effort reste connu meme si on bouge le bras en s'arretant.
  uint8_t history[AUTOPAUSE_WINDOW_SECONDS];
  int history_count;
  int history_next;
} AutoPause;

// Debut de seance : tout est oublie.
void autopause_reset(AutoPause *a);

// Agitation d'une seconde de mesures, en milli-g : somme des ecarts moyens
// des trois axes. La gravite (constante) ne compte pas.
int autopause_motion_mg(const int16_t *x, const int16_t *y, const int16_t *z,
                        int count);

// A appeler chaque seconde.
AutoPauseEvent autopause_tick(AutoPause *a, AutoPauseMode mode,
                              const AutoPauseInput *in);

#endif
