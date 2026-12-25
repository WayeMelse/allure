#include "autopause.h"

#include <string.h>

void autopause_reset(AutoPause *a) {
  memset(a, 0, sizeof(*a));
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

static void still_reset(AutoPause *a) {
  a->still_seconds = 0;
  a->history_count = 0;
  a->history_next = 0;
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

static AutoPauseEvent tick_active(AutoPause *a, int motion_mg, int bpm) {
  // Un geste isole ne remet pas l'immobilite a zero, un vrai mouvement si.
  if (a->move_seconds >= AUTOPAUSE_MOVE_SECONDS) {
    still_reset(a);
    return AUTOPAUSE_NONE;
  }

  if (motion_mg >= 0 && motion_mg < AUTOPAUSE_MOTION_MG) {
    a->still_seconds++;
  }

  if (bpm == 0) {
    return AUTOPAUSE_NONE;
  }

  a->history[a->history_next] = (uint8_t) bpm;
  a->history_next = (a->history_next + 1) % AUTOPAUSE_WINDOW_SECONDS;
  if (a->history_count < AUTOPAUSE_WINDOW_SECONDS) {
    a->history_count++;
  }

  if (a->still_seconds < AUTOPAUSE_STILL_SECONDS) {
    return AUTOPAUSE_NONE;
  }

  int highest = 0;
  for (int i = 0; i < a->history_count; i++) {
    if (a->history[i] > highest) {
      highest = a->history[i];
    }
  }

  if (highest - bpm < AUTOPAUSE_DROP_BPM) {
    return AUTOPAUSE_NONE;
  }

  a->suspended = true;
  a->low_bpm = bpm;
  a->rise_seconds = 0;
  a->move_seconds = 0;
  return AUTOPAUSE_SUSPEND;
}

static AutoPauseEvent tick_suspended(AutoPause *a, int bpm) {
  if (bpm > 0) {
    if (bpm < a->low_bpm) {
      a->low_bpm = bpm;
    }
    a->rise_seconds =
        bpm >= a->low_bpm + AUTOPAUSE_RISE_BPM ? a->rise_seconds + 1 : 0;
  }

  if (a->move_seconds < AUTOPAUSE_MOVE_SECONDS &&
      a->rise_seconds < AUTOPAUSE_MOVE_SECONDS) {
    return AUTOPAUSE_NONE;
  }

  autopause_reset(a);
  return AUTOPAUSE_RESUME;
}

AutoPauseEvent autopause_tick(AutoPause *a, int motion_mg, int bpm) {
  int smooth = smooth_bpm(a, bpm);

  // Mesure inconnue : ni mouvement, ni immobilite.
  if (motion_mg >= AUTOPAUSE_MOTION_MG) {
    a->move_seconds++;
  } else if (motion_mg >= 0) {
    a->move_seconds = 0;
  }

  return a->suspended ? tick_suspended(a, smooth)
                      : tick_active(a, motion_mg, smooth);
}
