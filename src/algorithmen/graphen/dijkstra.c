/* ju -- 2026 -- dijkstra.c
 * Die Suche in lib/route.c wählt den günstigsten offenen Knoten und
 * verbessert die Wege über seine Nachbarn. Laufzeit O(V²) mit Kostenmatrix.
 */
#include <stdio.h>
#include "beispielgraph.h"

int main(int argc, char **argv) {
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("dijkstra", "Dijkstra (kürzeste Wege)", "graph");
  trace_init_none();
  trace_note("Dijkstra ab A: Distanzen schätzen und über Kanten verbessern (relaxieren).");
  RouteGraph graph = beispielgraph();
  graph_anzeigen(&graph);
  RouteResult weg = graph_suchen(&graph, 0, 5);
  trace_done();

  if (weg.status == ROUTE_FOUND) {
    printf("Kürzeste Distanz A->F: %d\nPfad:", weg.cost);
    for (int i = 0; i < weg.count; ++i) printf(" %s", G_LABEL[weg.nodes[i]]);
    puts("");
  } else {
    puts(weg.status == ROUTE_UNREACHABLE ? "Ziel unerreichbar." : "Ungültiger Graph.");
  }
  if (trace_finish() != 0) return 1;
  return weg.status == ROUTE_FOUND ? 0 : 2;
}
