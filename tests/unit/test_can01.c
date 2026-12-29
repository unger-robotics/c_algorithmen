/* ju -- 2026 -- test_can01.c
 * Erwartungswerte stehen unabhängig von den Grenzkonstanten im Lernplan.
 */
#include "can01.h"
#include <inttypes.h>
#include <stdio.h>

typedef struct {
  const char *id;
  Can01Input input;
  uint32_t expected_percent;
  Can01Reason expected_reason;
} TestCase;

int main(void) {
  const TestCase cases[] = {
    // ID, Empfang, gültig, Abstand [mm], Alter [ms], Wunsch [%], Soll [%], Grund
    {"T01", {false, false,   0,  0, 50},  0, CAN01_NO_SAMPLE},
    {"T02", {true,  true,  201, 49, 50}, 50, CAN01_ALLOWED},
    {"T03", {true,  true,  200, 10, 50},  0, CAN01_TOO_CLOSE},
    {"T04", {true,  true,  199, 10, 50},  0, CAN01_TOO_CLOSE},
    {"T05", {true,  false, 500, 10, 50},  0, CAN01_INVALID_SAMPLE},
    {"T06", {true,  true,  500, 50, 50},  0, CAN01_STALE},
    {"T07", {true,  true,  500, 60, 50},  0, CAN01_STALE},
    {"Z01", {true,  true,  201, 10, 50}, 50, CAN01_ALLOWED},
    {"Z02", {true,  true,  500, 49, 50}, 50, CAN01_ALLOWED},
    {"Z03", {false, true,  500, 10, 50},  0, CAN01_NO_SAMPLE},
    {"T08", {true,  true,  201, 49, 37}, 37, CAN01_ALLOWED},
    {"0 %", {true,  true,  300,  0,  0},  0, CAN01_ALLOWED},
    {"100 %", {true, true, 300,  0, 100}, 100, CAN01_ALLOWED},
    {"101 %", {true, true, 300,  0, 101}, 0, CAN01_INVALID_REQUEST},
    {"Maximalalter", {true, true, 300, UINT32_MAX, 50}, 0, CAN01_STALE}
  };
  int failed = 0;
  for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
    const TestCase *test = &cases[i];
    Can01Result result = can01_decide(test->input);
    if (result.command_percent != test->expected_percent || result.reason != test->expected_reason) {
      fprintf(stderr, "%s: Soll %" PRIu32 " %% (Grund %d), Ist %" PRIu32 " %% (Grund %d)\n",
              test->id, test->expected_percent, test->expected_reason, result.command_percent, result.reason);
      failed = 1;
    }
  }
  if (!failed) printf("CAN-01: %zu Fälle bestanden.\n", sizeof cases / sizeof cases[0]);
  return failed;
}
