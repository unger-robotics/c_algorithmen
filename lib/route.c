/* ju -- 2026 -- route.c */
#include "route.h"
#include <stdbool.h>

RouteGraph route_empty_graph(int count) {
  RouteGraph graph = {0};
  if (count < 1 || count > ROUTE_MAX_NODES) return graph;
  graph.count = count;
  for (int u = 0; u < count; ++u)
    for (int v = 0; v < count; ++v)
      graph.cost[u][v] = ROUTE_NO_EDGE;
  return graph;
}

RouteResult route_dijkstra(const RouteGraph *graph, int start, int goal,
                           const RouteObserver *observer) {
  RouteResult result = {.status = ROUTE_INVALID, .cost = ROUTE_INFINITY};
  if (!graph || graph->count < 1 || graph->count > ROUTE_MAX_NODES ||
      start < 0 || start >= graph->count || goal < 0 || goal >= graph->count) return result;

  const int count = graph->count;
  // Erst vollständig prüfen, damit ungültige Daten keine halbe Animation erzeugen.
  for (int u = 0; u < count; ++u) {
    for (int v = 0; v < count; ++v) {
      int weight = graph->cost[u][v];
      if (weight < ROUTE_NO_EDGE || weight > ROUTE_MAX_WEIGHT) return result;
    }
  }

  int distance[ROUTE_MAX_NODES], previous[ROUTE_MAX_NODES];
  bool visited[ROUTE_MAX_NODES] = {false};
  for (int i = 0; i < count; ++i) {
    distance[i] = ROUTE_INFINITY;
    previous[i] = -1;
    if (observer && observer->set_distance) observer->set_distance(i, ROUTE_INFINITY);
  }
  distance[start] = 0;
  if (observer && observer->set_distance) observer->set_distance(start, 0);

  for (;;) {
    // Der günstigste noch offene Knoten hat bei nichtnegativen Kosten seinen Endwert.
    int u = -1, best = ROUTE_INFINITY;
    for (int i = 0; i < count; ++i) {
      if (!visited[i] && distance[i] < best) {
        best = distance[i];
        u = i;
      }
    }
    if (u < 0) break;
    visited[u] = true;
    if (observer && observer->visit) observer->visit(u);
    if (u == goal) break;

    for (int v = 0; v < count; ++v) {
      int weight = graph->cost[u][v];
      if (weight == ROUTE_NO_EDGE || visited[v]) continue;
      int candidate = distance[u] + weight;
      if (observer && observer->relax) observer->relax(u, v, candidate);
      if (candidate < distance[v]) {
        distance[v] = candidate;
        previous[v] = u;
        if (observer && observer->set_distance) observer->set_distance(v, candidate);
      }
    }
  }

  // Ein fehlender Vorgänger bedeutet nur am Start einen gültigen Ein-Knoten-Weg.
  if (!visited[goal]) {
    result.status = ROUTE_UNREACHABLE;
    return result;
  }
  result.status = ROUTE_FOUND;
  result.cost = distance[goal];
  for (int v = goal; v >= 0; v = previous[v]) ++result.count;
  int index = result.count;
  for (int v = goal; v >= 0; v = previous[v]) result.nodes[--index] = v;
  return result;
}
