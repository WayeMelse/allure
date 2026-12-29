#include "autopause.h"

#include <string.h>

void autopause_reset(AutoPause *a) {
  memset(a, 0, sizeof(*a));
  a->last_steps = AUTOPAUSE_STEPS_UNKNOWN;
}

static int axis_deviation(const int16_t *v, int count) {
  int32_t sum = 0;
  for (int i = 0; i < count; i++) {
    sum += v[i];
  }
  int32_t mean = sum / count;

  int32_t deviation = 0;
  for (int i = 0; i < count; i++) {
    int32_t d = v[i] - mean;
    deviation += d < 0 ? -d : d;
  }
  return (int) (deviation / count);
}

int autopause_motion_mg(const int16_t *x, const int16_t *y, const int16_t *z,
                        int count) {
  if (count <= 0) {
    return AUTOPAUSE_MOTION_UNKNOWN;
  }
  return axis_deviation(x, count) + axis_deviation(y, count) +
      axis_deviation(z, count);
}

// La mesure brute du capteur est bruitee : moyenne glissante sur ~4 s.
static int smooth_bpm(AutoPause *a, int bpm) {
  if (bpm <= 0 || bpm > 255) {
    return 0;
  }
  if (a->smooth_x16 == 0) {
    a->smooth_x16 = bpm * 16;
  } else {
    a->smooth_x16 += (bpm * 16 - a->smooth_x16) / 4;
  }
  return (a->smooth_x16 + 8) / 16;
}

static AutoPauseEvent suspend(AutoPause *a, int bpm) {
  a->suspended = true;
  a->low_bpm = bpm;
  a->rise_seconds = 0;
  a->move_seconds = 0;
  return AUTOPAUSE_SUSPEND;
}

static bool is_calm(int motion_mg) {
  return motion_mg >= 0 && motion_mg < AUTOPAUSE_MOTION_MG;
}

// Marche et course : plus aucun pas et le poignet calme. Le compteur de pas
// de la montre se met a jour par paquets ; le poignet, lui, bouge des qu'on
// marche.
static AutoPauseEvent tick_steps(AutoPause *a, const AutoPauseInput *in,
                                 int bpm) {
  if (in->steps >= 0) {
    if (a->last_steps >= 0 && in->steps > a->last_steps) {
      a->no_step_seconds = 0;
    }
    a->last_steps = in->steps;
  }

  if (a->move_seconds >= AUTOPAUSE_MOVE_SECONDS) {
    a->no_step_seconds = 0;
    return AUTOPAUSE_NONE;
  }

  if (is_calm(in->motion_mg)) {
    a->no_step_seconds++;
  }

  if (a->no_step_seconds < AUTOPAUSE_NO_STEP_SECONDS) {
    return AUTOPAUSE_NONE;
  }
  return suspend(a, bpm);
}

static int highest_recent_bpm(const AutoPause *a) {
  int highest = 0;
  for (int i = 0; i < a->history_count; i++) {
    if (a->history[i] > highest) {
      highest = a->history[i];
    }
  }
  return highest;
}

// Entrainement : coeur qui baisse vite, poignet calme ; ou coeur qui reste
// en zone bleue alors qu'on en etait sorti (pas pendant l'echauffement).
static AutoPauseEvent tick_heart(AutoPause *a, const AutoPauseInput *in,
                                 int bpm) {
  bool moving = a->move_seconds >= AUTOPAUSE_MOVE_SECONDS;

  // Un geste isole ne remet pas l'immobilite a zero, un vrai mouvement si.
  if (moving) {
    a->still_seconds = 0;
  } else if (is_calm(in->motion_mg)) {
    a->still_seconds++;
  }

  if (in->zone > 0) {
    a->left_blue = true;
    a->blue_seconds = 0;
  } else if (in->zone == 0 && a->left_blue) {
    a->blue_seconds++;
  }

  if (bpm > 0) {
    a->history[a->history_next] = (uint8_t) bpm;
    a->history_next = (a->history_next + 1) % AUTOPAUSE_WINDOW_SECONDS;
    if (a->history_count < AUTOPAUSE_WINDOW_SECONDS) {
      a->history_count++;
    }
  }

  if (a->blue_seconds >= AUTOPAUSE_BLUE_SECONDS) {
    return suspend(a, bpm);
  }

  if (moving || bpm == 0 || a->still_seconds < AUTOPAUSE_STILL_SECONDS) {
    return AUTOPAUSE_NONE;
  }

  if (highest_recent_bpm(a) - bpm < AUTOPAUSE_DROP_BPM) {
    return AUTOPAUSE_NONE;
  }
  return suspend(a, bpm);
}

static AutoPauseEvent tick_suspended(AutoPause *a, int bpm) {
  if (bpm > 0) {
    if (a->low_bpm == 0 || bpm < a->low_bpm) {
      a->low_bpm = bpm;
    }
    a->rise_seconds =
        bpm >= a->low_bpm + AUTOPAUSE_RISE_BPM ? a->rise_seconds + 1 : 0;
  }

  if (a->move_seconds < AUTOPAUSE_MOVE_SECONDS &&
      a->rise_seconds < AUTOPAUSE_MOVE_SECONDS) {
    return AUTOPAUSE_NONE;
  }

  // Tout recommence, sauf le souvenir d'etre sorti de la zone bleue.
  bool left_blue = a->left_blue;
  autopause_reset(a);
  a->left_blue = left_blue;
  return AUTOPAUSE_RESUME;
}

AutoPauseEvent autopause_tick(AutoPause *a, AutoPauseMode mode,
                              const AutoPauseInput *in) {
  int smooth = smooth_bpm(a, in->bpm);

  // Mesure inconnue : ni mouvement, ni immobilite.
  if (in->motion_mg >= AUTOPAUSE_MOTION_MG) {
    a->move_seconds++;
  } else if (in->motion_mg >= 0) {
    a->move_seconds = 0;
  }

  if (a->suspended) {
    return tick_suspended(a, smooth);
  }
  return mode == AUTOPAUSE_MODE_STEPS ? tick_steps(a, in, smooth)
                                      : tick_heart(a, in, smooth);
}
