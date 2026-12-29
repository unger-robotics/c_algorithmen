/* ju -- 2026 -- meineFkt.c */
#include "meineFkt.h"

int fac(int i) {
  if (i <= 0) return 1;
  return i * fac(i - 1);
}

int quersumme(int z, int b) {
  // Bei Basis 1 würde die Division den Rest nie verkleinern.
  if (b < 2) return -1;
  int summe = 0;
  while (z > 0) {
    summe += z % b;
    z /= b;
  }
  return summe;
}

int quadriere(int z) {
  return z * z;
}

int drittePotenz(int z) {
  return z * z * z;
}

unsigned long potenziere(int x, int y) {
  unsigned long ergebnis = 1;
  for (int i = 0; i < y; ++i) ergebnis *= (unsigned long)x;
  return ergebnis;
}
