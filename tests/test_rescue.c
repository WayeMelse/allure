#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/c/rescue.h"

static void fill(RescueState *r) {
  memset(r, 0, sizeof(*r));
  r->journal.activity = 1;
  r->journal.start_time = 1797000000u;
  r->journal.redline_seconds = 321;
  assert(journal_add_event(&r->journal, JE_ZONE, 0, 2));
  assert(journal_add_event(&r->journal, JE_BORNE, 700, 1));
  r->elapsed_seconds = 1450;
  r->paused_seconds = 75;
  r->left_time = 1797001525u;
  r->steps = 123456;
  r->bpm_sum = 9000000u;
  r->bpm_samples = 70000;
  r->zone_points = 210000;
  r->bpm_max = 188;
  r->start_bpm = 71;
  r->start_hour = 20;
  r->start_day = 20443;
  r->units_imperial = 1;
  for (int i = 0; i < 4; i++) r->zone_limits[i] = (uint8_t) (110 + 20 * i);
  r->zone_events = 3;
  r->borne_events = 4;
  r->flame_events = 5;
  r->borne_done = 600;
  r->flame_done = 7;
  r->alert_km_done = 800;
  r->alert_interval_done = 9;
  for (int i = 0; i < JOURNAL_ZONE_COUNT; i++) {
    r->zone_totals[i] = 100000u + (uint32_t) i;
  }
  r->pass_count = RESCUE_ZONE_PASSES;
  for (int i = 0; i < RESCUE_ZONE_PASSES; i++) {
    r->passes[i] = (RescueZonePass) {
        (uint32_t) (1000 * i), (uint32_t) (130 + i), (uint8_t) (i % 5)};
  }
  r->pass_index = 51;
  for (int i = 0; i < JOURNAL_MAX_EVENTS; i++) {
    r->zone_duration[i] = (uint16_t) (60000 + i);
  }
}

int main(void) {
  uint8_t j[JOURNAL_RECORD_SIZE];
  uint8_t s[RESCUE_STATE_SIZE + 1];
  RescueState a, b;

  // Une valeur persistante est limitee a 256 octets.
  assert(RESCUE_STATE_SIZE <= 256);

  // Aller-retour complet, sans deborder du bloc.
  fill(&a);
  s[RESCUE_STATE_SIZE] = 0xA5;
  rescue_encode(&a, j, s);
  assert(s[RESCUE_STATE_SIZE] == 0xA5);
  assert(rescue_decode(j, sizeof(j), s, RESCUE_STATE_SIZE, &b));
  assert(b.journal.activity == 1 && b.journal.start_time == 1797000000u);
  assert(b.journal.redline_seconds == 321 && b.journal.event_count == 2);
  assert(b.journal.events[1].seconds == 700);
  assert(b.elapsed_seconds == 1450 && b.paused_seconds == 75);
  assert(b.left_time == 1797001525u && b.steps == 123456);
  assert(b.bpm_sum == 9000000u && b.bpm_samples == 70000);
  assert(b.zone_points == 210000 && b.bpm_max == 188 && b.start_bpm == 71);
  assert(b.start_hour == 20 && b.start_day == 20443);
  assert(b.units_imperial == 1);
  assert(memcmp(a.zone_limits, b.zone_limits, 4) == 0);
  assert(b.zone_events == 3 && b.borne_events == 4 && b.flame_events == 5);
  assert(b.borne_done == 600 && b.flame_done == 7);
  assert(b.alert_km_done == 800 && b.alert_interval_done == 9);
  for (int i = 0; i < JOURNAL_ZONE_COUNT; i++) {
    assert(b.zone_totals[i] == a.zone_totals[i]);
  }
  assert(b.pass_count == RESCUE_ZONE_PASSES && b.pass_index == 51);
  for (int i = 0; i < RESCUE_ZONE_PASSES; i++) {
    assert(b.passes[i].start_seconds == a.passes[i].start_seconds);
    assert(b.passes[i].duration_seconds == a.passes[i].duration_seconds);
    assert(b.passes[i].zone == a.passes[i].zone);
  }
  assert(memcmp(a.zone_duration, b.zone_duration,
                sizeof(a.zone_duration)) == 0);

  // Aucun passage de zone en cours.
  a.pass_index = -1;
  a.pass_count = 0;
  rescue_encode(&a, j, s);
  assert(rescue_decode(j, sizeof(j), s, RESCUE_STATE_SIZE, &b));
  assert(b.pass_index == -1 && b.pass_count == 0);

  // Blocs absents, incomplets, abimes ou d'une autre version.
  assert(!rescue_decode(j, 0, s, RESCUE_STATE_SIZE, &b));
  assert(!rescue_decode(j, sizeof(j), s, 0, &b));
  assert(!rescue_decode(j, sizeof(j), s, RESCUE_STATE_SIZE - 1, &b));
  s[0] = RESCUE_VERSION + 1;
  assert(!rescue_decode(j, sizeof(j), s, RESCUE_STATE_SIZE, &b));
  a.pass_count = RESCUE_ZONE_PASSES + 1;
  rescue_encode(&a, j, s);
  assert(!rescue_decode(j, sizeof(j), s, RESCUE_STATE_SIZE, &b));
  fill(&a);
  a.pass_index = JOURNAL_MAX_EVENTS;
  rescue_encode(&a, j, s);
  assert(!rescue_decode(j, sizeof(j), s, RESCUE_STATE_SIZE, &b));

  // Deux blocs ecrits a des moments differents ne se melangent pas.
  uint8_t other[JOURNAL_RECORD_SIZE], unused[RESCUE_STATE_SIZE];
  fill(&a);
  rescue_encode(&a, j, s);
  a.elapsed_seconds++;
  rescue_encode(&a, other, unused);
  assert(!rescue_decode(other, sizeof(other), s, RESCUE_STATE_SIZE, &b));

  // Absence comptee comme une pause.
  uint32_t paused = 75;
  assert(rescue_add_absence(1450, &paused, 1000, 1600, 64800));
  assert(paused == 675);
  // Horloge reculee : absence nulle.
  assert(rescue_add_absence(1450, &paused, 2000, 1600, 64800));
  assert(paused == 675);
  // Limite de 18 h : juste atteinte, puis depassee.
  paused = 0;
  assert(rescue_add_absence(800, &paused, 0, 64000, 64800));
  assert(paused == 64000);
  paused = 1;
  assert(!rescue_add_absence(800, &paused, 0, 64000, 64800));
  assert(paused == 1);

  printf("OK : rescue\n");
  return 0;
}
