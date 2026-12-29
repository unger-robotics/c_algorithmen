/* ju -- 2026 -- can01.c */
#include "can01.h"

Can01Result can01_decide(Can01Input input) {
  // Vor dem ersten Empfang sind weder Alter noch gespeicherter Abstand aussagekräftig.
  if (!input.has_sample) return (Can01Result){0, CAN01_NO_SAMPLE};
  if (!input.is_sample_valid) return (Can01Result){0, CAN01_INVALID_SAMPLE};
  if (input.sample_age_ms >= CAN01_TIMEOUT_MS) return (Can01Result){0, CAN01_STALE};
  if (input.distance_mm <= CAN01_STOP_DISTANCE_MM) return (Can01Result){0, CAN01_TOO_CLOSE};
  if (input.requested_percent > 100U) return (Can01Result){0, CAN01_INVALID_REQUEST};
  return (Can01Result){input.requested_percent, CAN01_ALLOWED};
}
