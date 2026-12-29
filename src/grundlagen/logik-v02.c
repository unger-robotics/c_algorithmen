/* ju -- 26-Dez-18 -- logik-v02.c
   Logik in C: UND (&) - ODER (|) - XOR (^) - NEG (!)  (Textausgabe)
   Wie logik.c, aber mit schlichter Spalten-Textausgabe statt Markdown-Tabelle.
*/
#include <stdio.h>
#include "trace.h"

int main(int argc, char **argv) {
  char *msg = "\nLogik in C\n\nUND (&) - ODER (|) - XOR (^) - NEG (!)\n";
  int eingang_1 = 0, eingang_2 = 0;
  int und, oder, exklusiv_oder, negation;

  /* --- Trace (view "logik"): Wahrheitstabelle zeilenweise --- */
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("logik-v02", "Logik: UND / ODER / XOR / NEG", "logik");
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
  printf("\n  E1  E2  UND  ODER  XOR  \n");
  for (eingang_1 = 0; eingang_1 <= 1; eingang_1++)
    for (eingang_2 = 0; eingang_2 <= 1; eingang_2++) {
      und = eingang_1 & eingang_2; oder = eingang_1 | eingang_2; exklusiv_oder = eingang_1 ^ eingang_2;
      printf("  %d  %d  %d  %d  %d  \n", eingang_1, eingang_2, und, oder, exklusiv_oder);
    }

  // NEG (!)
  printf("\n  E1  NEG  \n");
  for (eingang_1 = 0; eingang_1 <= 1; eingang_1++) {
    negation = eingang_1;
    printf("  %d  %d  \n", eingang_1, !negation);
  }
  return trace_finish();
}
