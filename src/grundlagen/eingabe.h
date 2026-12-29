/* ju -- 2026 -- eingabe.h
 * Zeilenweise Eingabe für beide Übungen. Das Dateiende beendet den Dialog.
 */
#ifndef EINGABE_H
#define EINGABE_H

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Länge in Bytes ohne Zeilenende. Auch eine zu lange Zeile ganz verbrauchen,
// damit der Rest nicht zur Antwort auf die nächste Frage wird.
static bool lies_zeile(const char *frage, char *text, size_t kapazitaet) {
  for (;;) {
    fputs(frage, stdout);
    fflush(stdout);
    size_t anzahl = 0;
    bool ungueltig = false;
    int zeichen;
    while ((zeichen = getchar()) != EOF && zeichen != '\n') {
      if (zeichen == '\r') continue;  // auch CRLF akzeptieren
      if (zeichen == '\0' || anzahl + 1 >= kapazitaet) ungueltig = true;
      else text[anzahl++] = (char)zeichen;
    }
    if (zeichen == EOF && (ferror(stdin) || (anzahl == 0 && !ungueltig))) return false;
    if (!ungueltig) {
      text[anzahl] = '\0';
      return true;
    }
    printf("Ungültige Eingabe. Maximal %zu Bytes.\n", kapazitaet - 1);
  }
}

static bool lies_byte(const char *frage, unsigned int *wert) {
  char text[32];
  while (lies_zeile(frage, text, sizeof text)) {
    char *ende;
    errno = 0;
    long zahl = strtol(text, &ende, 10);
    if (!errno && ende != text && *ende == '\0' && zahl >= 0 && zahl <= 255) {
      *wert = (unsigned int)zahl;
      return true;
    }
    puts("Bitte eine ganze Zahl von 0 bis 255 eingeben.");
  }
  return false;
}

static bool lies_zahlenpaar(void) {
  unsigned int erste, zweite;
  if (!lies_byte("Erste Zahl (0 bis 255)? ", &erste) ||
      !lies_byte("Zweite Zahl (0 bis 255)? ", &zweite)) return false;
  printf("Eingabe pruefen - Zahlen: %u %u\n", erste, zweite);
  return true;
}

static bool noch_einmal(void) {
  char antwort[2];
  return lies_zeile("Noch einmal? [j/n] ", antwort, sizeof antwort) &&
         (antwort[0] == 'j' || antwort[0] == 'J');
}

#endif
