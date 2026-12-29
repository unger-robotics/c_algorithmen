/* ju -- 2026 -- amr_route_demo.c
 * Drei Wegnetze für einen autonomen mobilen Roboter. Dijkstra liefert die
 * Animation, A* dient als Vergleich der Knotenauswahl.
 */
#include "../../algorithmen/graphen/beispielgraph.h"
#include <stdio.h>

static int vergleiche(const RouteGraph *graph, const char *fall) {
  // Vorgegebene Untergrenzen für A bis F. Sie bleiben bei Sperrungen gültig,
  // da das Entfernen eines Gangs keinen Weg günstiger machen kann.
  const int restkosten[GN] = {6, 6, 3, 2, 4, 0};
  trace_graph_case(fall);
  graph_anzeigen(graph);
  RouteResult weg = graph_suchen(graph, 0, 5);
  RouteResult vergleich = route_astar(graph, 0, 5, restkosten, NULL);
  if (weg.status == ROUTE_INVALID || weg.status != vergleich.status || weg.cost != vergleich.cost) {
    fprintf(stderr, "Ungültiges Netz oder abweichende Suchergebnisse bei %s.\n", fall);
    return 1;
  }

  char ergebnis[96];
  if (weg.status == ROUTE_FOUND) {
    char pfad[GN * 2] = {0};
    for (int i = 0; i < weg.count; ++i) {
      pfad[2 * i] = G_LABEL[weg.nodes[i]][0];
      pfad[2 * i + 1] = (i + 1 == weg.count) ? '\0' : '-';
    }
    snprintf(ergebnis, sizeof ergebnis, "Weg %s · Kosten %d", pfad, weg.cost);
  } else {
    snprintf(ergebnis, sizeof ergebnis, "Ziel unerreichbar");
  }
  char text[192];
  snprintf(text, sizeof text, "%s · Besuchte Knoten bei Dijkstra %d, bei A* %d",
           ergebnis, weg.visited_count, vergleich.visited_count);
  printf("%s | %s\n", fall, text);
  trace_note(text);
  return 0;
}

int main(int argc, char **argv) {
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("amr_route_demo", "AMR · Wege von A nach F", "graph");
  trace_init_none();
  RouteGraph graph = beispielgraph();
  int fehler = vergleiche(&graph, "Alle Gänge frei");
  graph.cost[3][5] = graph.cost[5][3] = ROUTE_NO_EDGE;
  fehler |= vergleiche(&graph, "D–F gesperrt");
  for (int i = 0; i < GN; ++i) graph.cost[i][5] = graph.cost[5][i] = ROUTE_NO_EDGE;
  fehler |= vergleiche(&graph, "Ziel F abgetrennt");
  trace_done();
  return trace_finish() || fehler;
}
