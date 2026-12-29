/* ju - 15.1.18 - logik.c
   Logik in C: UND (&) - ODER (|) - XOR (^) - NEG (!)
   Verknüpfungen der Wahrheitswerte 0 (falsch) und 1 (wahr). Das Programm zählt
   alle Eingangskombinationen durch und stellt sie als Wahrheitstabelle dar.
*/
#include <stdio.h>
#include "trace.h"

int main(int argc, char **argv) {
  char *msg        = "\nLogik in C: UND (&) - ODER (|) - XOR (^) - NEG (!)\n";
  char *kopf    = "| **E1** | **E2** | **UND** | **ODER** | **XOR** |\n";
  char *trennlinie  = "|-------:|-------:|--------:|---------:|--------:|\n";
  char *kopf_negation   = "| **E1** | **NEG** | \n";
  char *trennlinie_negation = "|-------:|--------:| \n";
  int eingang_1 = 0, eingang_2 = 0;
  int und, oder, exklusiv_oder, negation;

  /* --- Trace (view "logik"): Wahrheitstabelle zeilenweise --- */
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("logik", "Logik: UND / ODER / XOR / NEG", "logik");
  trace_init_none();
  trace_note("Wahrheitstabelle: alle Eingangskombinationen E1,E2 durchgehen.");
  for (eingang_1 = 0; eingang_1 <= 1; eingang_1++)
    for (eingang_2 = 0; eingang_2 <= 1; eingang_2++) {
      int v[6] = { eingang_1, eingang_2, eingang_1 & eingang_2, eingang_1 | eingang_2, eingang_1 ^ eingang_2, !eingang_1 };
      trace_truthrow(v, 6);
    }
  trace_done();

  printf("%s", msg);

  // UND (&) - ODER (|) - XOR (^)
  printf("\n%s", kopf);
  printf("%s", trennlinie);
  for (eingang_1 = 0; eingang_1 <= 1; eingang_1++)
    for (eingang_2 = 0; eingang_2 <= 1; eingang_2++) {
      und = eingang_1 & eingang_2; oder = eingang_1 | eingang_2; exklusiv_oder = eingang_1 ^ eingang_2;
      printf("| %6d | %6d | %7d | %8d | %7d | \n", eingang_1, eingang_2, und, oder, exklusiv_oder);
    }

  // NEG (!)
  printf("\n%s", kopf_negation);
  printf("%s", trennlinie_negation);
  for (eingang_1 = 0; eingang_1 <= 1; eingang_1++) {
    negation = eingang_1;
    printf("| %6d | %7d | \n", eingang_1, !negation);
  }
  return trace_finish();
}
