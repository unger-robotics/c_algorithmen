/* ju -- 2026 -- bitweisesODER-v02.c
   bitweises ODER (|) — Tabelle mit Dezimal, Hexadezimal und Binaer.
   macOS-portiert: das Windows-spezifische itoa() wurde durch binstr() ersetzt.
   Zusätzlich mit Bit-Visualisierung (view "bits").
*/
#include <stdio.h>
#include <stddef.h>
#include "bitsviz.h"

/* binstr: vorzeichenlose Zahl -> Binaerstring (Ersatz fuer itoa(zahl,puffer,2)).
   Fuehrende Nullen werden weggelassen; die Zahl 0 ergibt "0". */
static char *binstr(unsigned int wert, char *puffer, size_t n) {
  size_t i = 0;
  int begonnen = 0;
  for (int b = (int)(sizeof(wert) * 8) - 1; b >= 0 && i + 1 < n; b--) {
    unsigned int bit = (wert >> b) & 1u;
    if (bit) begonnen = 1;
    if (begonnen || b == 0) puffer[i++] = (char)('0' + bit);
  }
  puffer[i] = '\0';
  return puffer;
}

int main(int argc, char **argv) {
  char puffer[33];
  unsigned int eingang_1   = 12;        /* 0b1100 */
  unsigned int eingang_2   = 10;        /* 0b1010 */
  unsigned int oder = eingang_1 | eingang_2;   /* 0b1110 = 14 */

  int bitbreite = 8, a[8], b[8], r[8];
  bits_of(eingang_1, a, bitbreite); bits_of(eingang_2, b, bitbreite);
  for (int i = 0; i < bitbreite; i++) r[i] = -1;

  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("bitweisesODER-v02", "Bitweises ODER (|) v02", "bits");
  trace_init_none();
  trace_bitrow(0, "E1 = 12", a, bitbreite);
  trace_bitrow(1, "E2 = 10", b, bitbreite);
  trace_bitrow(2, "E1 | E2", r, bitbreite);
  trace_note("Spaltenweise ODER: Ergebnisbit 1, wenn mindestens ein Bit 1 ist.");
  for (int c = 0; c < bitbreite; c++) { trace_bitcol(c); int v = a[c] | b[c]; trace_bitset(2, c, v); r[c] = v; }
  trace_done();

  printf("\nbitweises ODER (|)\n\n");
  printf("  Operanden   DEZ   HEX   BIN\n");
  printf("  #           %3u   0x%x   0b%s\n", eingang_1,   eingang_1,   binstr(eingang_1,   puffer, sizeof puffer));
  printf("  ODER        %3u   0x%x   0b%s\n", eingang_2,   eingang_2,   binstr(eingang_2,   puffer, sizeof puffer));
  printf("  Erg.        %3u   0x%x   0b%s\n", oder, oder, binstr(oder, puffer, sizeof puffer));
  return trace_finish();
}
/* Ausgabe
bitweises ODER (|)

  Operanden   DEZ   HEX   BIN
  #            12   0xc   0b1100
  ODER         10   0xa   0b1010
  Erg.         14   0xe   0b1110
*/
