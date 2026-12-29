/* ju -- 2026 -- test_route.c */
#include <assert.h>
#include <stdio.h>
#include "route.h"
#include "../../src/algorithmen/graphen/beispielgraph.h"

static void pruefe_weg(const RouteGraph *graph, int ziel, int kosten,
                       const int *knoten, int anzahl) {
  RouteResult weg = route_dijkstra(graph, 0, ziel, NULL);
  assert(weg.status == ROUTE_FOUND && weg.cost == kosten);
  assert(weg.count == anzahl);
  for (int i = 0; i < anzahl; ++i) assert(weg.nodes[i] == knoten[i]);
}

int main(void) {
  RouteGraph graph = beispielgraph();
  pruefe_weg(&graph, 5, 7, (int[]){0, 2, 3, 5}, 4);
  pruefe_weg(&graph, 0, 0, (int[]){0}, 1);

  graph.cost[3][5] = graph.cost[5][3] = ROUTE_NO_EDGE;
  pruefe_weg(&graph, 5, 10, (int[]){0, 2, 5}, 3);
  graph.cost[2][5] = graph.cost[5][2] = 0;
  pruefe_weg(&graph, 5, 4, (int[]){0, 2, 5}, 3);
  for (int i = 0; i < GN; ++i) graph.cost[i][5] = graph.cost[5][i] = ROUTE_NO_EDGE;
  RouteResult weg = route_dijkstra(&graph, 0, 5, NULL);
  assert(weg.status == ROUTE_UNREACHABLE && weg.count == 0 && weg.cost == ROUTE_INFINITY);

  assert(route_dijkstra(NULL, 0, 0, NULL).status == ROUTE_INVALID);
  assert(route_dijkstra(&graph, -1, 0, NULL).status == ROUTE_INVALID);
  assert(route_dijkstra(&graph, 0, GN, NULL).status == ROUTE_INVALID);
  graph.cost[0][1] = -2;
  assert(route_dijkstra(&graph, 0, 1, NULL).status == ROUTE_INVALID);
  graph.cost[0][1] = ROUTE_MAX_WEIGHT + 1;
  assert(route_dijkstra(&graph, 0, 1, NULL).status == ROUTE_INVALID);
  graph = route_empty_graph(ROUTE_MAX_NODES);
  for (int i = 1; i < graph.count; ++i) graph.cost[i - 1][i] = ROUTE_MAX_WEIGHT;
  weg = route_dijkstra(&graph, 0, graph.count - 1, NULL);
  assert(weg.status == ROUTE_FOUND && weg.count == graph.count);
  assert(weg.cost == (graph.count - 1) * ROUTE_MAX_WEIGHT);
  puts("test_route: OK");
  return 0;
}
