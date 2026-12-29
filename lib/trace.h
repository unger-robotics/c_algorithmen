/* ju -- 2026 -- trace.h */
/** @file trace.h
 *  @brief Schreibe einen JSON-Trace zur Zeit.
 *
 *  Nach trace_init() folgen trace_begin(), genau eine Initialisierung,
 *  die Ereignisse, trace_done() und trace_finish(). Ohne aktiven Trace
 *  bleiben die Ereignisse wirkungslos. Der Aufrufer prüft Indizes und
 *  Längen und übergibt gültige, nullterminierte UTF-8-Texte. Arrays
 *  müssen für die angegebene Anzahl lesbar sein. Alle Indizes beginnen
 *  bei null. Schreibfehler werden beim Abschluss gemeldet.
 */
#ifndef TRACE_H
#define TRACE_H

#include <limits.h>
#include <stdint.h>

/// Kennzeichnet ein fehlendes Koordinatenpaar.
#define TRACE_NONE INT_MIN

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Öffne die mit --trace angeforderte Datei zum Schreiben.
 * @param argc Anzahl der Kommandozeilenargumente.
 * @param argv Argumente inklusive Programmname und optionalem Dateipfad.
 * @return 1 bei geöffnetem Trace, 0 ohne Option, −1 bei fehlendem Pfad oder Öffnungsfehler.
 */
int trace_init(int argc, char **argv);

/**
 * @brief Prüfe, ob Ereignisse geschrieben werden.
 * @return 1 bei geöffneter Datei, sonst 0.
 */
int trace_is_active(void);

/**
 * @brief Schreibe den Kopf vor der Initialisierung.
 * @param algo Eindeutiger Dateiname ohne Endung.
 * @param titel Deutscher Titel für die Anzeige.
 * @param view Im Player registrierter Name der Ansicht.
 */
void trace_begin(const char *algo, const char *titel, const char *view);

/**
 * @brief Setze die Anfangswerte eines Feldes.
 * @param a Werte in Anzeigereihenfolge.
 * @param n Anzahl der Werte ab null.
 */
void trace_init_array(const int *a, int n);

/**
 * @brief Erzeuge ein Buchstabenfeld mit einem Zeichen pro Byte.
 * @param s ASCII-Text, keine mehrbytekodierten Zeichen.
 */
void trace_init_string(const char *s);

/**
 * @brief Beginne ohne Anfangsdaten, etwa für einen Graphen.
 */
void trace_init_none(void);

/**
 * @brief Lege die Anordnung der späteren Knoten fest.
 * @param layout Darstellung tree, chain-h, chain-v oder hash.
 */
void trace_init_layout(const char *layout);

/**
 * @brief Zeige eine Erklärung beim betreffenden Schritt.
 * @param text Erklärtext für den Player.
 */
void trace_note(const char *text);

/**
 * @brief Markiere den letzten Schritt vor dem Schließen.
 */
void trace_done(void);

/* Felder */

/**
 * @brief Markiere die verglichenen Elemente.
 * @param i Erster Feldindex.
 * @param j Zweiter Feldindex.
 */
void trace_compare(int i, int j);

/**
 * @brief Vertausche die angezeigten Werte.
 * @param i Erster Feldindex.
 * @param j Zweiter Feldindex.
 */
void trace_swap(int i, int j);

/**
 * @brief Aktualisiere einen angezeigten Wert.
 * @param i Feldindex.
 * @param val Neuer ganzzahliger Wert.
 */
void trace_set(int i, int val);

/**
 * @brief Markiere mehrere Elemente gleichzeitig.
 * @param idx Feldindizes.
 * @param n Anzahl der Indizes ab null.
 */
void trace_highlight(const int *idx, int n);

/**
 * @brief Kennzeichne eine endgültige Position oder eine gezogene Zahl.
 * @param i Feldindex, beim Lotto Zahl minus eins.
 */
void trace_mark_sorted(int i);

/**
 * @brief Verschiebe einen benannten Zeiger.
 * @param name Name des Zeigers.
 * @param i Zielindex im Feld.
 */
void trace_pointer(const char *name, int i);

/**
 * @brief Markiere einen Treffer der Suche.
 * @param i Gefundener Feldindex oder Knoten-ID.
 */
void trace_found(int i);

/* Datenstrukturen */

/**
 * @brief Füge einen Knoten zur Darstellung hinzu.
 * @param id Eindeutige nichtnegative Knoten-ID.
 * @param val Angezeigter Schlüssel.
 * @param parent Eltern-ID oder negativer Wert für eine Wurzel.
 * @param pos Seite left oder right, sonst NULL.
 */
void trace_node(int id, int val, int parent, const char *pos);

/**
 * @brief Entferne einen Knoten und seine Verbindungen.
 * @param id Vorhandene Knoten-ID.
 */
void trace_remove_node(int id);

/**
 * @brief Verbinde zwei Elemente einer Datenstruktur.
 * @param from ID des Ausgangsknotens.
 * @param to ID des Folgeknotens.
 */
void trace_edge(int from, int to);

/**
 * @brief Markiere den aktuell besuchten Knoten.
 * @param id Vorhandene Knoten-ID.
 */
void trace_visit(int id);

/**
 * @brief Zeige den Vergleich eines Schlüssels mit einem Knoten.
 * @param id ID des betrachteten Knotens.
 * @param val Gesuchter oder einzufügender Schlüssel.
 */
void trace_compare_node(int id, int val);

/**
 * @brief Aktualisiere ein Fach der Hashtabelle.
 * @param idx Index des Fachs.
 * @param ids Knoten-IDs in Reihenfolge.
 * @param n Anzahl der IDs ab null.
 */
void trace_bucket(int idx, const int *ids, int n);

/* Graphen */

/**
 * @brief Füge einen Graphknoten mit optionaler Position ein.
 * @param id Eindeutige nichtnegative Knoten-ID.
 * @param label Angezeigter Name.
 * @param x Horizontale Bildposition 0 bis 100 oder TRACE_NONE.
 * @param y Vertikale Bildposition 0 bis 100 oder TRACE_NONE.
 */
void trace_gnode(int id, const char *label, int x, int y);

/**
 * @brief Zeichne eine Kante zwischen zwei Knoten.
 * @param from Ausgangs-ID.
 * @param to Ziel-ID.
 * @param w Abstrakte Kosten ab null, negative Werte blenden das Gewicht aus.
 * @param directed 0 für ungerichtet, sonst gerichtet.
 */
void trace_gedge(int from, int to, int w, int directed);

/**
 * @brief Hebe die noch zu besuchenden Knoten hervor.
 * @param ids Knoten-IDs in Besuchsreihenfolge.
 * @param n Anzahl der IDs ab null.
 */
void trace_frontier(const int *ids, int n);

/**
 * @brief Zeige eine mögliche Verbesserung auf einer Kante.
 * @param from Ausgangs-ID.
 * @param to Ziel-ID.
 * @param dist Kandidatenkosten vom Start über die Kante.
 */
void trace_relax(int from, int to, int dist);

/**
 * @brief Zeige die bisher günstigsten Kosten vom Start.
 * @param id Knoten-ID.
 * @param dist Kosten oder ROUTE_INFINITY für noch nicht erreichte Knoten.
 */
void trace_set_dist(int id, int dist);

/**
 * @brief Zeige den gefundenen Weg.
 * @param ids Knoten-IDs vom Start bis zum Ziel.
 * @param n Anzahl der Knoten, mindestens einer.
 */
void trace_path(const int *ids, int n);

/**
 * @brief Beginne eine neue Variante im selben Graph-Trace.
 * @param label Beschreibung des Wegnetzes für die Auswahl im Player.
 */
void trace_graph_case(const char *label);

/**
 * @brief Zeichne Eingaben und Ergebnis eines simulierten CAN-01-Aufrufs auf.
 * @param id Testkennung.
 * @param has_sample Empfang seit Start, 0 oder 1.
 * @param is_sample_valid Gültigkeit des Messwerts, 0 oder 1.
 * @param distance_mm Dekodierter Abstand in mm.
 * @param sample_age_ms Alter seit Empfang in ms.
 * @param requested_percent Fahrwunsch in Prozent.
 * @param command_percent Ergebnis in Prozent.
 * @param reason Begründung aus der C-Demo.
 */
void trace_can01(const char *id, int has_sample, int is_sample_valid,
                 uint32_t distance_mm, uint32_t sample_age_ms,
                 uint32_t requested_percent, uint32_t command_percent, const char *reason);

/* Schaltung, Bitoperationen und Wahrheitstabelle */

/**
 * @brief Zeige eine Schalterkombination der Übung.
 * @param zaehler Nummer von 1 bis 128.
 * @param schalter Zustände der Schalter, jeweils 0 oder 1.
 * @param n Anzahl der Schalter, hier sieben.
 * @param lampe Lampenzustand 0 oder 1.
 */
void trace_circuit(int zaehler, const int *schalter, int n, int lampe);

/**
 * @brief Lege eine Bitzeile an.
 * @param id Zeilenindex.
 * @param label Beschriftung des Operanden.
 * @param bits Bits von links nach rechts, −1 für leere Zellen.
 * @param n Anzahl der Bits ab null.
 */
void trace_bitrow(int id, const char *label, const int *bits, int n);

/**
 * @brief Trage ein einzelnes Bit in eine bestehende Zeile ein.
 * @param id Zeilenindex.
 * @param col Spaltenindex.
 * @param val Bitwert 0 oder 1.
 */
void trace_bitset(int id, int col, int val);

/**
 * @brief Markiere die aktuell verarbeitete Bitspalte.
 * @param col Spaltenindex.
 */
void trace_bitcol(int col);

/**
 * @brief Hänge eine Zeile der Wahrheitstabelle an.
 * @param werte E1, E2, UND, ODER, XOR und Negation von E1.
 * @param n Anzahl der Spalten, hier sechs.
 */
void trace_truthrow(const int *werte, int n);

/**
 * @brief Schließe die Ausgabe einschließlich gepufferter Daten.
 * @return 0 bei Erfolg oder inaktivem Trace, 1 bei Schreib- oder Schließfehler.
 */
int trace_finish(void);

#ifdef __cplusplus
}
#endif

#endif
