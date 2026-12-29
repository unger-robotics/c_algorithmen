/* ju - 15.1.18 - bitweisesUND.c
   bitweises UND (&): Ergebnisbit ist 1, nur wenn beide Eingangsbits 1 sind.
   Wahrheitstabelle:  0&0=0   0&1=0   1&0=0   1&1=1
   Typische Anwendung: einzelne Bits ausblenden (Maskieren).
*/
#include "bitsviz.h"

int main(int argc, char **argv) {
  int operand_a = 10, operand_b = 12, bitbreite = 8;
  int a[8], b[8], r[8];
  bits_of((unsigned)operand_a, a, bitbreite);
  bits_of((unsigned)operand_b, b, bitbreite);
  for (int i = 0; i < bitbreite; i++) r[i] = -1;

  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("bitweisesUND", "Bitweises UND (&)", "bits");
  trace_init_none();
  trace_bitrow(0, "A = 10", a, bitbreite);
  trace_bitrow(1, "B = 12", b, bitbreite);
  trace_bitrow(2, "A & B", r, bitbreite);
  trace_note("Spaltenweise: Ergebnisbit = (A-Bit) UND (B-Bit), also 1 nur wenn beide 1.");
  for (int c = 0; c < bitbreite; c++) { trace_bitcol(c); int v = a[c] & b[c]; trace_bitset(2, c, v); r[c] = v; }
  trace_done();

  printf("\nBitweises UND (&)\n\n");
  printf("A    = %3d = 0b", operand_a);     print_bits(a, bitbreite); printf("\n");
  printf("B    = %3d = 0b", operand_b);     print_bits(b, bitbreite); printf("\n");
  printf("A&B  = %3d = 0b", operand_a & operand_b); print_bits(r, bitbreite); printf("\n");
  return trace_finish();
}
