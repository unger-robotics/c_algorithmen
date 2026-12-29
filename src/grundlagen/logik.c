/* ju - 15.1.18 - logik.c
   Logik in C: UND (&) - ODER (|) - XOR (^) - NEG (!)
   Verknüpfungen der Wahrheitswerte 0 (falsch) und 1 (wahr). Das Programm zählt
   alle Eingangskombinationen durch und stellt sie als Wahrheitstabelle dar.
*/
#include <stdio.h>
#include "trace.h"

int main(int argc, char **argv) {
  char *msg        = "\nLogik in C: UND (&) - ODER (|) - XOR (^) - NEG (!)\n";
  char *tblKopf    = "| **E1** | **E2** | **UND** | **ODER** | **XOR** |\n";
  char *tblStrich  = "|-------:|-------:|--------:|---------:|--------:|\n";
  char *tbl2Kopf   = "| **E1** | **NEG** | \n";
  char *tbl2Strich = "|-------:|--------:| \n";
  int E1 = 0, E2 = 0;
  int UND, ODER, XOR, NEG;

  /* --- Trace (view "logik"): Wahrheitstabelle zeilenweise --- */
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("logik", "Logik: UND / ODER / XOR / NEG", "logik");
  trace_init_none();
  trace_note("Wahrheitstabelle: alle Eingangskombinationen E1,E2 durchgehen.");
  for (E1 = 0; E1 <= 1; E1++)
    for (E2 = 0; E2 <= 1; E2++) {
      int v[6] = { E1, E2, E1 & E2, E1 | E2, E1 ^ E2, !E1 };
      trace_truthrow(v, 6);
    }
  trace_done();

  printf("%s", msg);

  // UND (&) - ODER (|) - XOR (^)
  printf("\n%s", tblKopf);
  printf("%s", tblStrich);
  for (E1 = 0; E1 <= 1; E1++)
    for (E2 = 0; E2 <= 1; E2++) {
      UND = E1 & E2; ODER = E1 | E2; XOR = E1 ^ E2;
      printf("| %6d | %6d | %7d | %8d | %7d | \n", E1, E2, UND, ODER, XOR);
    }

  // NEG (!)
  printf("\n%s", tbl2Kopf);
  printf("%s", tbl2Strich);
  for (E1 = 0; E1 <= 1; E1++) {
    NEG = E1;
    printf("| %6d | %7d | \n", E1, !NEG);
  }
  return trace_finish();
}
