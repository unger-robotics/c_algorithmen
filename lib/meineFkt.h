/* ju -- 2026 -- meineFkt.h */
/** @file meineFkt.h
 *  @brief Ganzzahlige Rechenübungen. Für vorzeichenbehaftete Produkte muss
 *  der Aufrufer vorab sicherstellen, dass das Ergebnis in int passt.
 */
#ifndef MEINE_FKT_H
#define MEINE_FKT_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Berechne die Fakultät rekursiv.
 * @param i Ganzzahl. Bei 32-Bit-int ist höchstens 12 zulässig.
 * @return Fakultät für positive Werte, sonst per Übungskonvention 1.
 */
int fac(int i);

/**
 * @brief Summiere die Ziffern in der gewählten Basis.
 * @param z Für positive Werte werden alle Ziffern ausgewertet.
 * @param b Zahlenbasis ab 2.
 * @return Bei ungültiger Basis −1, sonst für z ≤ 0 null oder die Ziffernsumme.
 */
int quersumme(int z, int b);

/**
 * @brief Bilde das Quadrat einer ganzen Zahl.
 * @param z Faktor mit darstellbarem Quadrat.
 * @return Produkt aus z und z.
 */
int quadriere(int z);

/**
 * @brief Bilde die dritte Potenz. Der öffentliche Name bleibt kompatibel.
 * @param z Basis mit darstellbarer dritter Potenz.
 * @return Kubus mit dem Vorzeichen der Basis.
 */
int drittePotenz(int z);

/**
 * @brief Berechne eine ganzzahlige Potenz durch Multiplikation.
 * @param x Nichtnegative Basis.
 * @param y Nichtnegativer Exponent.
 * @return Potenz in unsigned long mit dessen Überlaufverhalten. Auch 0 hoch 0 ergibt 1.
 */
unsigned long potenziere(int x, int y);

#ifdef __cplusplus
}
#endif

#endif
