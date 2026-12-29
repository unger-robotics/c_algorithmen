/* ju -- 2026 -- eingabe-user-pruefen-v02.c
 * Kurzfassung der Übung für zwei Bytewerte von 0 bis 255.
 */
#include "eingabe.h"

int main(void) {
  puts("Eingabe pruefen");
  while (lies_zahlenpaar() && noch_einmal()) {
    // Die nächste Runde liest zwei neue Werte.
  }
  return ferror(stdin) ? 1 : 0;
}
