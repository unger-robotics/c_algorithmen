/* ju -- 2026 -- eingabe-user-pruefen.c
 * Drei Buchstaben, eine Textzeile und zwei Bytewerte lesen.
 */
#include "eingabe.h"

static bool lies_buchstabe(char *buchstabe) {
  char text[2];
  while (lies_zeile("Buchstabe (A-Z, a-z)? ", text, sizeof text)) {
    char c = text[0];
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
      *buchstabe = c;
      return true;
    }
    puts("Bitte einen Buchstaben eingeben.");
  }
  return false;
}

int main(void) {
  do {
    char a, b, c;
    if (!lies_buchstabe(&a) || !lies_buchstabe(&b) || !lies_buchstabe(&c)) break;
    printf("Eingabe pruefen - Zeichen: %c %c %c\n", a, b, c);

    char text[50 + 1];  // 50 Nutzbytes und das abschließende Nullzeichen
    if (!lies_zeile("Text (maximal 50 Bytes, Ende mit Enter)? ", text, sizeof text)) break;
    printf("Eingabe pruefen - Text: %s\n", text);
    if (!lies_zahlenpaar()) break;
  } while (noch_einmal());
  return ferror(stdin) ? 1 : 0;
}
