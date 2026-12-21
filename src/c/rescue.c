#include "rescue.h"

#include <string.h>

// Ecriture et lecture octet par octet, comme le journal.
static uint8_t *put(uint8_t *p, uint32_t v, int size) {
  for (int i = 0; i < size; i++) {
    *p++ = (uint8_t) (v >> (8 * i));
  }
  return p;
}

static uint32_t get(const uint8_t **p, int size) {
  uint32_t v = 0;
  for (int i = 0; i < size; i++) {
    v |= (uint32_t) *(*p)++ << (8 * i);
  }
  return v;
}

static uint32_t clamp16(uint32_t v) {
  return v > UINT16_MAX ? UINT16_MAX : v;
}

void rescue_encode(const RescueState *r, uint8_t *journal_block,
                   uint8_t *state_block) {
  JournalSession journal = r->journal;
  // Repere commun aux deux blocs, avec l'heure de debut.
  journal.active_seconds = (uint16_t) r->elapsed_seconds;
  journal_encode(&journal, journal_block, JOURNAL_RECORD_SIZE);

  uint8_t *p = state_block;
  p = put(p, RESCUE_VERSION, 1);
  p = put(p, r->journal.start_time, 4);
  p = put(p, r->elapsed_seconds, 4);
  p = put(p, r->paused_seconds, 4);
  p = put(p, r->left_time, 4);
  p = put(p, r->steps, 4);
  p = put(p, r->bpm_sum, 4);
  p = put(p, r->bpm_samples, 4);
  p = put(p, r->zone_points, 4);
  p = put(p, r->bpm_max, 1);
  p = put(p, r->start_bpm, 1);
  p = put(p, r->start_hour, 1);
  p = put(p, r->start_day, 4);
  p = put(p, r->units_imperial, 1);
  for (int i = 0; i < 4; i++) {
    p = put(p, r->zone_limits[i], 1);
  }
  p = put(p, r->zone_events, 1);
  p = put(p, r->borne_events, 1);
  p = put(p, r->flame_events, 1);
  p = put(p, r->borne_done, 2);
  p = put(p, r->flame_done, 2);
  p = put(p, r->alert_km_done, 2);
  p = put(p, r->alert_interval_done, 2);
  for (int i = 0; i < JOURNAL_ZONE_COUNT; i++) {
    p = put(p, r->zone_totals[i], 4);
  }
  p = put(p, r->pass_count, 1);
  for (int i = 0; i < RESCUE_ZONE_PASSES; i++) {
    p = put(p, clamp16(r->passes[i].start_seconds), 2);
    p = put(p, clamp16(r->passes[i].duration_seconds), 2);
    p = put(p, r->passes[i].zone, 1);
  }
  p = put(p, (uint8_t) r->pass_index, 1);
  for (int i = 0; i < JOURNAL_MAX_EVENTS; i++) {
    p = put(p, r->zone_duration[i], 2);
  }
}

bool rescue_decode(const uint8_t *journal_block, int journal_length,
                   const uint8_t *state_block, int state_length,
                   RescueState *r) {
  memset(r, 0, sizeof(*r));
  if (state_length < RESCUE_STATE_SIZE ||
      state_block[0] != RESCUE_VERSION ||
      !journal_decode(journal_block, journal_length, &r->journal)) {
    return false;
  }

  const uint8_t *p = state_block + 1;
  uint32_t start_time = get(&p, 4);
  r->elapsed_seconds = get(&p, 4);
  if (start_time != r->journal.start_time ||
      (uint16_t) r->elapsed_seconds != r->journal.active_seconds) {
    return false;
  }

  r->paused_seconds = get(&p, 4);
  r->left_time = get(&p, 4);
  r->steps = get(&p, 4);
  r->bpm_sum = get(&p, 4);
  r->bpm_samples = get(&p, 4);
  r->zone_points = get(&p, 4);
  r->bpm_max = (uint8_t) get(&p, 1);
  r->start_bpm = (uint8_t) get(&p, 1);
  r->start_hour = (uint8_t) get(&p, 1);
  r->start_day = get(&p, 4);
  r->units_imperial = (uint8_t) get(&p, 1);
  for (int i = 0; i < 4; i++) {
    r->zone_limits[i] = (uint8_t) get(&p, 1);
  }
  r->zone_events = (uint8_t) get(&p, 1);
  r->borne_events = (uint8_t) get(&p, 1);
  r->flame_events = (uint8_t) get(&p, 1);
  r->borne_done = (uint16_t) get(&p, 2);
  r->flame_done = (uint16_t) get(&p, 2);
  r->alert_km_done = (uint16_t) get(&p, 2);
  r->alert_interval_done = (uint16_t) get(&p, 2);
  for (int i = 0; i < JOURNAL_ZONE_COUNT; i++) {
    r->zone_totals[i] = get(&p, 4);
  }
  r->pass_count = (uint8_t) get(&p, 1);
  for (int i = 0; i < RESCUE_ZONE_PASSES; i++) {
    r->passes[i].start_seconds = get(&p, 2);
    r->passes[i].duration_seconds = get(&p, 2);
    r->passes[i].zone = (uint8_t) get(&p, 1);
    if (r->passes[i].zone >= JOURNAL_ZONE_COUNT) {
      return false;
    }
  }
  r->pass_index = (int8_t) get(&p, 1);
  for (int i = 0; i < JOURNAL_MAX_EVENTS; i++) {
    r->zone_duration[i] = (uint16_t) get(&p, 2);
  }

  return r->pass_count <= RESCUE_ZONE_PASSES &&
      r->pass_index >= -1 && r->pass_index < JOURNAL_MAX_EVENTS;
}

bool rescue_add_absence(uint32_t elapsed, uint32_t *paused,
                        uint32_t left_time, uint32_t now,
                        uint32_t max_total) {
  uint32_t absence = now > left_time ? now - left_time : 0;
  uint64_t total = (uint64_t) elapsed + *paused + absence;

  if (total > max_total) {
    return false;
  }

  *paused += absence;
  return true;
}
