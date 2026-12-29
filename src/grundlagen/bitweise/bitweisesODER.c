/* ju - 15.1.18 - bitweisesODER.c
   bitweises ODER (|): Ergebnisbit ist 1, wenn mindestens ein Eingangsbit 1 ist.
   Wahrheitstabelle:  0|0=0   0|1=1   1|0=1   1|1=1
   Typische Anwendung: einzelne Bits gezielt setzen.
*/
#include "bitsviz.h"

int main(int argc, char **argv) {
  int operand_a = 10, operand_b = 12, bitbreite = 8;
  int a[8], b[8], r[8];
  bits_of((unsigned)operand_a, a, bitbreite);
  bits_of((unsigned)operand_b, b, bitbreite);
  for (int i = 0; i < bitbreite; i++) r[i] = -1;

  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("bitweisesODER", "Bitweises ODER (|)", "bits");
  trace_init_none();
  trace_bitrow(0, "A = 10", a, bitbreite);
  trace_bitrow(1, "B = 12", b, bitbreite);
  trace_bitrow(2, "A | B", r, bitbreite);
  trace_note("Spaltenweise: Ergebnisbit = (A-Bit) ODER (B-Bit), also 1 wenn mindestens eins 1 ist.");
  for (int c = 0; c < bitbreite; c++) { trace_bitcol(c); int v = a[c] | b[c]; trace_bitset(2, c, v); r[c] = v; }
  trace_done();

  printf("\nBitweises ODER (|)\n\n");
  printf("A    = %3d = 0b", operand_a);     print_bits(a, bitbreite); printf("\n");
  printf("B    = %3d = 0b", operand_b);     print_bits(b, bitbreite); printf("\n");
  printf("A|B  = %3d = 0b", operand_a | operand_b); print_bits(r, bitbreite); printf("\n");
  return trace_finish();
}
