#include <assert.h>
#include <stdio.h>

#include "../src/c/autopause.h"

#define MOVE 300
#define STILL 10

// Entrainement, sans zone ni pas connus : la regle de la baisse du coeur.
static AutoPauseEvent tick(AutoPause *a, int motion, int bpm) {
  AutoPauseInput in = {motion, bpm, AUTOPAUSE_ZONE_UNKNOWN,
                       AUTOPAUSE_STEPS_UNKNOWN};
  return autopause_tick(a, AUTOPAUSE_MODE_HEART, &in);
}

// Entrainement avec la zone de FC.
static int run_zone(AutoPause *a, int n, int motion, int bpm, int zone,
                    AutoPauseEvent *event) {
  AutoPauseInput in = {motion, bpm, zone, AUTOPAUSE_STEPS_UNKNOWN};
  *event = AUTOPAUSE_NONE;
  for (int i = 1; i <= n; i++) {
    *event = autopause_tick(a, AUTOPAUSE_MODE_HEART, &in);
    if (*event != AUTOPAUSE_NONE) return i;
  }
  return 0;
}

// Marche : steps_per_s pas par seconde a partir de *steps.
static int walk(AutoPause *a, int n, int motion, int *steps, int steps_per_s,
                AutoPauseEvent *event) {
  *event = AUTOPAUSE_NONE;
  for (int i = 1; i <= n; i++) {
    *steps += steps_per_s;
    AutoPauseInput in = {motion, 0, AUTOPAUSE_ZONE_UNKNOWN, *steps};
    *event = autopause_tick(a, AUTOPAUSE_MODE_STEPS, &in);
    if (*event != AUTOPAUSE_NONE) return i;
  }
  return 0;
}

// Avance de n secondes a FC constante ; renvoie la seconde (1..n) du premier
// evenement, ou 0, et l'evenement dans *event.
static int run(AutoPause *a, int n, int motion, int bpm, AutoPauseEvent *event) {
  *event = AUTOPAUSE_NONE;
  for (int i = 1; i <= n; i++) {
    *event = tick(a, motion, bpm);
    if (*event != AUTOPAUSE_NONE) return i;
  }
  return 0;
}

// FC qui varie de step battements toutes les every secondes.
static int ramp(AutoPause *a, int n, int motion, int from, int step, int every,
                AutoPauseEvent *event) {
  *event = AUTOPAUSE_NONE;
  for (int i = 1; i <= n; i++) {
    *event = tick(a, motion, from + step * (i / every));
    if (*event != AUTOPAUSE_NONE) return i;
  }
  return 0;
}

static void suspend(AutoPause *a) {
  AutoPauseEvent e;
  autopause_reset(a);
  assert(run(a, 60, MOVE, 150, &e) == 0);
  assert(ramp(a, 60, STILL, 150, -1, 2, &e) > 0);
  assert(e == AUTOPAUSE_SUSPEND && a->suspended);
}

int main(void) {
  AutoPause a;
  AutoPauseEvent e;
  int s;

  // Vrai arret : immobile et coeur qui baisse d'un battement par 2 s.
  autopause_reset(&a);
  assert(run(&a, 120, MOVE, 150, &e) == 0);
  s = ramp(&a, 60, STILL, 150, -1, 2, &e);
  assert(e == AUTOPAUSE_SUSPEND);
  assert(s >= AUTOPAUSE_STILL_SECONDS && s <= 35);

  // Baisse tres rapide : jamais avant 20 s.
  autopause_reset(&a);
  run(&a, 30, MOVE, 160, &e);
  s = ramp(&a, 60, STILL, 160, -2, 1, &e);
  assert(e == AUTOPAUSE_SUSPEND && s == AUTOPAUSE_STILL_SECONDS);

  // Feu rouge de 15 s : rien, meme si le coeur baisse.
  autopause_reset(&a);
  run(&a, 30, MOVE, 150, &e);
  assert(ramp(&a, 15, STILL, 150, -1, 1, &e) == 0);
  assert(run(&a, 60, MOVE, 135, &e) == 0);

  // Poignet immobile, coeur stable (poignees fixes) : rien.
  autopause_reset(&a);
  assert(run(&a, 1800, STILL, 145, &e) == 0);

  // Poignet immobile, effort qui s'allege lentement (1 bpm par 8 s) : rien.
  autopause_reset(&a);
  assert(ramp(&a, 320, STILL, 160, -1, 8, &e) == 0);

  // En mouvement, coeur qui chute : rien.
  autopause_reset(&a);
  run(&a, 30, MOVE, 160, &e);
  assert(ramp(&a, 60, MOVE, 160, -1, 1, &e) == 0);

  // Sans capteur cardiaque : jamais de suspension.
  autopause_reset(&a);
  assert(run(&a, 600, STILL, 0, &e) == 0);

  // Mesure de mouvement absente : jamais de suspension.
  autopause_reset(&a);
  assert(ramp(&a, 100, AUTOPAUSE_MOTION_UNKNOWN, 170, -1, 1, &e) == 0);

  // Un geste isole (regarder l'heure) n'empeche pas la suspension.
  autopause_reset(&a);
  run(&a, 30, MOVE, 150, &e);
  assert(ramp(&a, 10, STILL, 150, -1, 2, &e) == 0);
  assert(tick(&a, MOVE, 145) == AUTOPAUSE_NONE);
  assert(tick(&a, MOVE, 145) == AUTOPAUSE_NONE);
  assert(ramp(&a, 30, STILL, 145, -1, 2, &e) > 0 && e == AUTOPAUSE_SUSPEND);

  // Reprise : 3 s de mouvement, meme sans FC.
  suspend(&a);
  assert(run(&a, 10, MOVE, 0, &e) == AUTOPAUSE_MOVE_SECONDS);
  assert(e == AUTOPAUSE_RESUME && !a.suspended);

  // Pas de reprise sur un geste court.
  suspend(&a);
  assert(run(&a, 2, MOVE, 125, &e) == 0);
  assert(run(&a, 30, STILL, 125, &e) == 0);
  assert(a.suspended);

  // Repos prolonge : reste suspendue.
  assert(ramp(&a, 300, STILL, 125, -1, 10, &e) == 0);

  // Reprise par le coeur, poignet immobile.
  suspend(&a);
  assert(run(&a, 60, STILL, 110, &e) == 0);
  s = ramp(&a, 60, STILL, 110, 1, 1, &e);
  assert(e == AUTOPAUSE_RESUME && s >= AUTOPAUSE_RISE_BPM && s <= 20);

  // Apres une reprise, tout recommence : pas de suspension immediate.
  assert(run(&a, AUTOPAUSE_STILL_SECONDS - 1, STILL, 100, &e) == 0);

  // Agitation : immobile sous gravite = 0, puis oscillation.
  int16_t x[4] = {0, 0, 0, 0}, z[4] = {-1000, -1000, -1000, -1000};
  int16_t y[4] = {-200, 200, -200, 200};
  assert(autopause_motion_mg(x, x, z, 4) == 0);
  assert(autopause_motion_mg(x, y, z, 4) == 200);
  assert(autopause_motion_mg(x, y, z, 0) == AUTOPAUSE_MOTION_UNKNOWN);

  // Le pic d'effort survit a un geste plus long en s'arretant (boire).
  autopause_reset(&a);
  assert(run(&a, 60, MOVE, 150, &e) == 0);
  assert(ramp(&a, 10, STILL, 150, -1, 2, &e) == 0);
  assert(run(&a, 5, MOVE, 145, &e) == 0);
  s = ramp(&a, 40, STILL, 145, -1, 2, &e);
  assert(e == AUTOPAUSE_SUSPEND && s == AUTOPAUSE_STILL_SECONDS);

  // Zone bleue : l'echauffement ne suspend pas.
  autopause_reset(&a);
  assert(run_zone(&a, 600, STILL, 95, 0, &e) == 0);
  // Sorti de la zone bleue, puis 60 s d'affilee en bleu : suspension.
  // (bras en mouvement : la regle de la baisse du coeur ne joue pas)
  assert(run_zone(&a, 120, MOVE, 130, 2, &e) == 0);
  assert(run_zone(&a, 30, MOVE, 100, 0, &e) == 0);
  assert(run_zone(&a, 5, MOVE, 112, 1, &e) == 0);
  s = run_zone(&a, 90, MOVE, 100, 0, &e);
  assert(e == AUTOPAUSE_SUSPEND && s == AUTOPAUSE_BLUE_SECONDS);
  // Reprise par le mouvement ; on reste en bleu : nouvelle suspension,
  // sans avoir a ressortir de la zone bleue.
  assert(run_zone(&a, 10, MOVE, 100, 0, &e) == AUTOPAUSE_MOVE_SECONDS);
  assert(e == AUTOPAUSE_RESUME && a.left_blue);
  s = run_zone(&a, 90, STILL, 100, 0, &e);
  assert(e == AUTOPAUSE_SUSPEND && s == AUTOPAUSE_BLUE_SECONDS);

  // Marche : 15 s sans pas, poignet calme : suspension.
  int steps = 1000;
  autopause_reset(&a);
  assert(walk(&a, 300, MOVE, &steps, 2, &e) == 0);
  s = walk(&a, 30, STILL, &steps, 0, &e);
  assert(e == AUTOPAUSE_SUSPEND && s == AUTOPAUSE_NO_STEP_SECONDS);
  // Reprise des qu'on remarche.
  assert(walk(&a, 10, MOVE, &steps, 2, &e) == AUTOPAUSE_MOVE_SECONDS);
  assert(e == AUTOPAUSE_RESUME);

  // Marche : un paquet de pas en retard repousse la suspension.
  autopause_reset(&a);
  assert(walk(&a, 120, MOVE, &steps, 2, &e) == 0);
  assert(walk(&a, 10, STILL, &steps, 0, &e) == 0);
  steps += 12;
  s = walk(&a, 30, STILL, &steps, 0, &e);
  assert(e == AUTOPAUSE_SUSPEND && s == AUTOPAUSE_NO_STEP_SECONDS);

  // Marche, poignet calme mais pas qui augmentent (poussette) : rien.
  autopause_reset(&a);
  assert(walk(&a, 300, STILL, &steps, 2, &e) == 0);

  // Marche, compteur de pas indisponible : le poignet suffit.
  autopause_reset(&a);
  for (int i = 0; i < AUTOPAUSE_NO_STEP_SECONDS - 1; i++) {
    AutoPauseInput in = {STILL, 0, AUTOPAUSE_ZONE_UNKNOWN,
                         AUTOPAUSE_STEPS_UNKNOWN};
    assert(autopause_tick(&a, AUTOPAUSE_MODE_STEPS, &in) == AUTOPAUSE_NONE);
  }
  AutoPauseInput last = {STILL, 0, AUTOPAUSE_ZONE_UNKNOWN,
                         AUTOPAUSE_STEPS_UNKNOWN};
  assert(autopause_tick(&a, AUTOPAUSE_MODE_STEPS, &last) == AUTOPAUSE_SUSPEND);
  // Le coeur apparait pendant la suspension : pas de fausse reprise.
  assert(run(&a, 30, STILL, 110, &e) == 0 && a.suspended);

  printf("OK : autopause\n");
  return 0;
}
