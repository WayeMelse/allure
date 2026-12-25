#include <assert.h>
#include <stdio.h>

#include "../src/c/autopause.h"

#define MOVE 300
#define STILL 10

// Avance de n secondes a FC constante ; renvoie la seconde (1..n) du premier
// evenement, ou 0, et l'evenement dans *event.
static int run(AutoPause *a, int n, int motion, int bpm, AutoPauseEvent *event) {
  *event = AUTOPAUSE_NONE;
  for (int i = 1; i <= n; i++) {
    *event = autopause_tick(a, motion, bpm);
    if (*event != AUTOPAUSE_NONE) return i;
  }
  return 0;
}

// FC qui varie de step battements toutes les every secondes.
static int ramp(AutoPause *a, int n, int motion, int from, int step, int every,
                AutoPauseEvent *event) {
  *event = AUTOPAUSE_NONE;
  for (int i = 1; i <= n; i++) {
    *event = autopause_tick(a, motion, from + step * (i / every));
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
  assert(autopause_tick(&a, MOVE, 145) == AUTOPAUSE_NONE);
  assert(autopause_tick(&a, MOVE, 145) == AUTOPAUSE_NONE);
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

  printf("OK : autopause\n");
  return 0;
}
