/* ju -- 2026 -- route.h */
/** @file route.h
 *  @brief Kürzeste Wege für kleine Lehrgraphen.
 */
#ifndef ROUTE_H
#define ROUTE_H

/// Obergrenze für den festen Speicherbedarf der Übung.
#define ROUTE_MAX_NODES 16
/// Negative Markierung, damit auch Kanten mit Kosten null darstellbar sind.
#define ROUTE_NO_EDGE (-1)
/// Gemeinsamer Anzeigewert für noch unerreichte Knoten im Player.
#define ROUTE_INFINITY 1000000000
/// Selbst die Summe aus 16 Kanten bleibt kleiner als ROUTE_INFINITY.
#define ROUTE_MAX_WEIGHT ((ROUTE_INFINITY - 1) / ROUTE_MAX_NODES)

/// Quadratische Kostenmatrix. Die Zeile beschreibt den Ausgangsknoten.
typedef struct {
  int count; ///< Anzahl der aktiven Knoten, 1 bis ROUTE_MAX_NODES.
  int cost[ROUTE_MAX_NODES][ROUTE_MAX_NODES]; ///< Kosten oder ROUTE_NO_EDGE.
} RouteGraph;

/// Ergebniszustände der Suche.
typedef enum {
  ROUTE_INVALID,     ///< Graph oder Knotenangabe ist ungültig.
  ROUTE_UNREACHABLE, ///< Keine Verbindung zum Ziel.
  ROUTE_FOUND        ///< Gültiger Weg, auch für Start gleich Ziel.
} RouteStatus;

/// Bei fehlendem Weg bleibt die Knotenfolge leer.
typedef struct {
  RouteStatus status; ///< Nur ROUTE_FOUND erlaubt die Auswertung der Kosten.
  int cost; ///< Summe abstrakter Kantengewichte, sonst ROUTE_INFINITY.
  int visited_count; ///< Bis zum Ergebnis abgeschlossene Knoten.
  int count; ///< Anzahl der belegten Plätze in nodes.
  int nodes[ROUTE_MAX_NODES]; ///< Reihenfolge vom Start bis zum Ziel.
} RouteResult;

/// Optionale Beobachter für die schrittweise Darstellung. Jeder darf NULL sein.
typedef struct {
  void (*set_distance)(int node, int cost); ///< Neue Kostenschätzung.
  void (*visit)(int node); ///< Knoten mit endgültigen Kosten.
  void (*relax)(int from, int to, int cost); ///< Kosten des geprüften Umwegs.
} RouteObserver;

/**
 * @brief Erzeuge einen Graphen ohne Kanten.
 * @param count Knotenzahl von 1 bis ROUTE_MAX_NODES.
 * @return Leere Matrix, bei ungültiger Größe mit count gleich null.
 */
RouteGraph route_empty_graph(int count);

/**
 * @brief Suche mit Dijkstra in einer Kostenmatrix in O(V²).
 * @param graph Matrix mit Gewichten von 0 bis ROUTE_MAX_WEIGHT oder ROUTE_NO_EDGE.
 * @param start Startindex ab null und kleiner als die Knotenzahl.
 * @param goal Zielindex im gleichen Bereich.
 * @param observer Optionale Anzeige der Zwischenschritte, NULL für reine Berechnung.
 * @return Weg und Kosten oder ROUTE_UNREACHABLE bzw. ROUTE_INVALID ohne Weg.
 */
RouteResult route_dijkstra(const RouteGraph *graph, int start, int goal,
                           const RouteObserver *observer);

/**
 * @brief Vergleiche Dijkstra mit A* und einer konsistenten Restkostenschätzung.
 * @param graph Kostenmatrix wie bei route_dijkstra().
 * @param start Gültiger Startindex.
 * @param goal Gültiger Zielindex.
 * @param estimate Mindestens count Werte von 0 bis ROUTE_INFINITY, am Ziel 0.
 *        Für jede Kante muss h(u) ≤ Gewicht(u,v) + h(v) gelten.
 * @param observer Optionale Anzeige der bisherigen Wegkosten, sonst NULL.
 * @return Weg und Kosten wie bei Dijkstra. Ungültige Schätzung ergibt ROUTE_INVALID.
 */
RouteResult route_astar(const RouteGraph *graph, int start, int goal,
                        const int *estimate, const RouteObserver *observer);

#endif
