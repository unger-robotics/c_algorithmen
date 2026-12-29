/* ju -- 2026 -- can01_demo.c
 * Synthetische Eingaben der CAN-01-Übung. Kein Zugriff auf einen CAN-Bus.
 */
#include "can01.h"
#include "trace.h"
#include <inttypes.h>
#include <stdio.h>

typedef struct {
  const char *id;
  Can01Input input;
} Beispiel;

static const char *begruendung(Can01Reason grund) {
  switch (grund) {
    case CAN01_NO_SAMPLE: return "Keine Nachricht empfangen";
    case CAN01_INVALID_SAMPLE: return "Messwert ungültig";
    case CAN01_STALE: return "Datenalter ab 50 ms";
    case CAN01_TOO_CLOSE: return "Abstand bis einschließlich 200 mm";
    case CAN01_INVALID_REQUEST: return "Ungültiger Fahrwunsch";
    case CAN01_ALLOWED: return "Fahrwunsch übernommen";
  }
  return "Unbekannter Zustand";
}

int main(int argc, char **argv) {
  const Beispiel faelle[] = {
    // Empfang, gültig, Abstand [mm], Alter [ms], Wunsch [%]
    {"T01", {false, false,   0,  0, 50}},
    {"T02", {true,  true,  201, 49, 50}},
    {"T03", {true,  true,  200, 10, 50}},
    {"T04", {true,  true,  199, 10, 50}},
    {"T05", {true,  false, 500, 10, 50}},
    {"T06", {true,  true,  500, 50, 50}},
    {"T07", {true,  true,  500, 60, 50}},
    {"Z01", {true,  true,  201, 10, 50}},
    {"Z02", {true,  true,  500, 49, 50}},
    {"Z03", {false, true,  500, 10, 50}},
    {"T08", {true,  true,  201, 49, 37}}
  };
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("can01_demo", "CAN-01 · Motorfreigabe", "can01");
  trace_init_none();
  puts("CAN-01 · Simulation | Empfang | Gültig | Abstand | Alter | Wunsch → Soll");
  for (size_t i = 0; i < sizeof faelle / sizeof faelle[0]; ++i) {
    Can01Input eingang = faelle[i].input;
    Can01Result ergebnis = can01_decide(eingang);
    const char *grund = begruendung(ergebnis.reason);
    printf("%s | %s | %s | %" PRIu32 " mm | %" PRIu32 " ms | %" PRIu32 " %% → %" PRIu32 " %% | %s\n",
           faelle[i].id, eingang.has_sample ? "ja" : "nein", eingang.is_sample_valid ? "ja" : "nein",
           eingang.distance_mm, eingang.sample_age_ms, eingang.requested_percent,
           ergebnis.command_percent, grund);
    trace_can01(faelle[i].id, eingang.has_sample, eingang.is_sample_valid,
                eingang.distance_mm, eingang.sample_age_ms, eingang.requested_percent,
                ergebnis.command_percent, grund);
  }
  trace_done();
  return trace_finish();
}
