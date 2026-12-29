/* ju -- 2026 -- route.c */
#include "route.h"
#include <stdbool.h>
#include <stddef.h>

RouteGraph route_empty_graph(int count) {
  RouteGraph graph = {0};
  if (count < 1 || count > ROUTE_MAX_NODES) return graph;
  graph.count = count;
  for (int u = 0; u < count; ++u)
    for (int v = 0; v < count; ++v)
      graph.cost[u][v] = ROUTE_NO_EDGE;
  return graph;
}

static RouteResult search(const RouteGraph *graph, int start, int goal,
                          const int *estimate, const RouteObserver *observer) {
  RouteResult result = {.status = ROUTE_INVALID, .cost = ROUTE_INFINITY};
  if (!graph || graph->count < 1 || graph->count > ROUTE_MAX_NODES ||
      start < 0 || start >= graph->count || goal < 0 || goal >= graph->count) return result;

  const int count = graph->count;
  if (estimate) {
    if (estimate[goal] != 0) return result;
    for (int i = 0; i < count; ++i)
      if (estimate[i] < 0 || estimate[i] > ROUTE_INFINITY) return result;
  }
  // Erst vollständig prüfen, damit ungültige Daten keine halbe Animation erzeugen.
  for (int u = 0; u < count; ++u) {
    for (int v = 0; v < count; ++v) {
      int weight = graph->cost[u][v];
      if (weight < ROUTE_NO_EDGE || weight > ROUTE_MAX_WEIGHT) return result;
      // Konsistenz erlaubt, jeden Knoten höchstens einmal abzuschließen.
      if (estimate && weight != ROUTE_NO_EDGE && estimate[u] > weight + estimate[v]) return result;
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
    // Dijkstra priorisiert g, A* priorisiert g + h. Die Wegkosten bleiben g.
    int u = -1, best = 0;
    for (int i = 0; i < count; ++i) {
      if (visited[i] || distance[i] == ROUTE_INFINITY) continue;
      int priority = distance[i] + (estimate ? estimate[i] : 0);
      if (u < 0 || priority < best) {
        best = priority;
        u = i;
      }
    }
    if (u < 0) break;
    visited[u] = true;
    ++result.visited_count;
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

RouteResult route_dijkstra(const RouteGraph *graph, int start, int goal,
                           const RouteObserver *observer) {
  return search(graph, start, goal, NULL, observer);
}

RouteResult route_astar(const RouteGraph *graph, int start, int goal,
                        const int *estimate, const RouteObserver *observer) {
  if (!estimate) return (RouteResult){.status = ROUTE_INVALID, .cost = ROUTE_INFINITY};
  return search(graph, start, goal, estimate, observer);
}
