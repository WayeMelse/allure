#ifndef RESCUE_H
#define RESCUE_H

#include <stdbool.h>
#include <stdint.h>

#include "journal.h"

// Copie de secours d'une seance interrompue (appui long sur Retour).
// Deux blocs persistants : la seance (format du journal), puis le suivi.
#define RESCUE_VERSION 1
#define RESCUE_JOURNAL_KEY 22
#define RESCUE_STATE_KEY 23
#define RESCUE_STATE_SIZE 222
#define RESCUE_ZONE_PASSES 8

typedef struct {
  uint32_t start_seconds;
  uint32_t duration_seconds;
  uint8_t zone;
} RescueZonePass;

typedef struct {
  JournalSession journal;
  uint32_t elapsed_seconds;
  uint32_t paused_seconds;
  uint32_t left_time;  // heure de la fermeture
  uint32_t steps;
  uint32_t bpm_sum;
  uint32_t bpm_samples;
  uint32_t zone_points;
  uint8_t bpm_max;
  uint8_t start_bpm;
  uint8_t start_hour;
  uint32_t start_day;
  uint8_t units_imperial;
  uint8_t zone_limits[4];
  uint8_t zone_events;
  uint8_t borne_events;
  uint8_t flame_events;
  uint16_t borne_done;
  uint16_t flame_done;
  uint16_t alert_km_done;
  uint16_t alert_interval_done;
  uint32_t zone_totals[JOURNAL_ZONE_COUNT];
  uint8_t pass_count;
  RescueZonePass passes[RESCUE_ZONE_PASSES];
  int8_t pass_index;  // evenement du passage en cours, -1 si aucun
  uint16_t zone_duration[JOURNAL_MAX_EVENTS];
} RescueState;

// journal_block : JOURNAL_RECORD_SIZE octets. state_block : RESCUE_STATE_SIZE.
void rescue_encode(const RescueState *r, uint8_t *journal_block,
                   uint8_t *state_block);

// Refuse un bloc absent, abime, ou deux blocs de fermetures differentes.
bool rescue_decode(const uint8_t *journal_block, int journal_length,
                   const uint8_t *state_block, int state_length,
                   RescueState *r);

// L'absence compte comme une pause. Renvoie false, sans rien changer, si la
// duree totale depasserait max_total : la seance ne peut plus que se terminer.
bool rescue_add_absence(uint32_t elapsed, uint32_t *paused,
                        uint32_t left_time, uint32_t now,
                        uint32_t max_total);

#endif
