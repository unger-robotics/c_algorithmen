/* ju -- 2026 -- dfs.c
 * Tiefensuche (DFS): folgt jedem Pfad so weit wie möglich, bevor zurück-
 * gegangen wird (hier rekursiv).
 * Matrix hier O(V²) im schlechtesten Fall, mit Nachbarschaftslisten O(V+E).
 */
#include <stdio.h>
#include "beispielgraph.h"

static int besucht[GN];
static int reihenfolge[GN], rlen;

static void dfs(const RouteGraph *graph, int u) {
  besucht[u] = 1;
  trace_visit(u);
  reihenfolge[rlen++] = u;
  // In den ersten unbesuchten Nachbarn absteigen und erst danach den nächsten
  // probieren. Die Rekursion ist hier der (implizite) Stack der Tiefensuche.
  for (int v = 0; v < GN; v++)
    if (graph->cost[u][v] != ROUTE_NO_EDGE && !besucht[v]) dfs(graph, v);
}

int main(int argc, char **argv) {
  if (trace_init(argc, argv) < 0) return 1;
  trace_begin("dfs", "Tiefensuche (DFS)", "graph");
  trace_init_none();
  trace_note("DFS ab A: einem Pfad bis zum Ende folgen, dann zurückgehen.");
  RouteGraph graph = beispielgraph();
  graph_anzeigen(&graph);

  dfs(&graph, 0);
  trace_done();

  printf("DFS-Reihenfolge ab A:");
  for (int i = 0; i < rlen; i++) printf(" %s", G_LABEL[reihenfolge[i]]);
  printf("\n");
  return trace_finish();
}
