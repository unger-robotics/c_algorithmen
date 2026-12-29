/* ju -- 2026 -- beispielgraph.h
 * Gemeinsamer Lehrgraph mit ungerichteten Kanten. Die Koordinaten dienen
 * nur der Zeichnung. Gewichte sind Kosten ohne physikalische Einheit.
 */
#ifndef BEISPIELGRAPH_H
#define BEISPIELGRAPH_H
#include "route.h"
#include "trace.h"

#define GN 6
static const char *const G_LABEL[GN] = {"A", "B", "C", "D", "E", "F"};
static const int G_X[GN] = {12, 50, 30, 72, 18, 60};
static const int G_Y[GN] = {25, 12, 52, 40, 85, 82};

static inline RouteGraph beispielgraph(void) {
  const int kanten[][3] = {  /* von, nach, Gewicht */
    {0, 1, 2}, {0, 2, 4}, {1, 3, 5}, {2, 3, 1},
    {2, 4, 3}, {2, 5, 6}, {3, 5, 2}, {4, 5, 4}
  };
  RouteGraph graph = route_empty_graph(GN);
  for (int i = 0; i < (int)(sizeof kanten / sizeof kanten[0]); ++i) {
    int a = kanten[i][0], b = kanten[i][1];
    graph.cost[a][b] = graph.cost[b][a] = kanten[i][2];
  }
  return graph;
}

static inline void graph_anzeigen(const RouteGraph *graph) {
  for (int i = 0; i < GN; ++i) trace_gnode(i, G_LABEL[i], G_X[i], G_Y[i]);
  for (int u = 0; u < GN; ++u)
    for (int v = u + 1; v < GN; ++v)
      if (graph->cost[u][v] != ROUTE_NO_EDGE)
        trace_gedge(u, v, graph->cost[u][v], 0);
}

static inline RouteResult graph_suchen(const RouteGraph *graph, int start, int ziel) {
  const RouteObserver anzeige = {trace_set_dist, trace_visit, trace_relax};
  RouteResult weg = route_dijkstra(graph, start, ziel, &anzeige);
  if (weg.status == ROUTE_FOUND) trace_path(weg.nodes, weg.count);
  else if (weg.status == ROUTE_UNREACHABLE) trace_note("Ziel unerreichbar.");
  else trace_note("Ungültiger Graph.");
  return weg;
}

#endif
