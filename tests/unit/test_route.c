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

// Unabhängige Referenz mit Floyd-Warshall. Entferne jede mögliche
// Kombination der acht Gänge und prüfe alle Start-Ziel-Paare.
static void pruefe_alle_sperrungen(void) {
  const RouteGraph original = beispielgraph();
  const int restkosten[GN] = {6, 6, 3, 2, 4, 0};
  for (unsigned int maske = 0; maske < 256; ++maske) {
    RouteGraph graph = original;
    unsigned int bit = 1;
    for (int u = 0; u < GN; ++u) {
      for (int v = u + 1; v < GN; ++v) {
        if (graph.cost[u][v] == ROUTE_NO_EDGE) continue;
        if (maske & bit) graph.cost[u][v] = graph.cost[v][u] = ROUTE_NO_EDGE;
        bit <<= 1;
      }
    }
    assert(bit == 256);
    int soll[GN][GN];
    for (int u = 0; u < GN; ++u) {
      for (int v = 0; v < GN; ++v) {
        int wert = graph.cost[u][v];
        soll[u][v] = wert < 0 ? ROUTE_INFINITY : wert;
      }
      soll[u][u] = 0;
    }
    for (int k = 0; k < GN; ++k)
      for (int u = 0; u < GN; ++u)
        for (int v = 0; v < GN; ++v) {
          int umweg = soll[u][k] + soll[k][v];
          if (umweg < soll[u][v]) soll[u][v] = umweg;
        }
    for (int u = 0; u < GN; ++u) {
      for (int v = 0; v < GN; ++v) {
        RouteResult weg = route_dijkstra(&graph, u, v, NULL);
        assert(weg.cost == soll[u][v]);
        assert(weg.status == (weg.cost == ROUTE_INFINITY ? ROUTE_UNREACHABLE : ROUTE_FOUND));
        if (v == 5) {
          RouteResult vergleich = route_astar(&graph, u, v, restkosten, NULL);
          assert(vergleich.status == weg.status && vergleich.cost == soll[u][v]);
        }
        if (weg.status == ROUTE_UNREACHABLE) {
          assert(weg.count == 0);
          continue;
        }
        assert(weg.count >= 1 && weg.count <= GN);
        assert(weg.nodes[0] == u && weg.nodes[weg.count - 1] == v);
        int summe = 0;
        for (int i = 1; i < weg.count; ++i) {
          int kosten = graph.cost[weg.nodes[i - 1]][weg.nodes[i]];
          assert(kosten >= 0);
          summe += kosten;
        }
        assert(summe == weg.cost);
      }
    }
  }
}

int main(void) {
  pruefe_alle_sperrungen();
  RouteGraph graph = beispielgraph();
  int estimate[GN] = {6, 6, 3, 2, 4, 0};
  RouteResult astar = route_astar(&graph, 0, 5, estimate, NULL);
  assert(astar.status == ROUTE_FOUND && astar.cost == 7 && astar.count == 4);
  assert(astar.visited_count == 4 && route_dijkstra(&graph, 0, 5, NULL).visited_count == 6);
  assert(route_astar(&graph, 5, 5, estimate, NULL).cost == 0);
  assert(route_astar(&graph, 0, 5, NULL, NULL).status == ROUTE_INVALID);
  assert(route_astar(&graph, 0, 4, estimate, NULL).status == ROUTE_INVALID);
  pruefe_weg(&graph, 5, 7, (int[]){0, 2, 3, 5}, 4);
  pruefe_weg(&graph, 0, 0, (int[]){0}, 1);

  graph.cost[3][5] = graph.cost[5][3] = ROUTE_NO_EDGE;
  pruefe_weg(&graph, 5, 10, (int[]){0, 2, 5}, 3);
  assert(route_astar(&graph, 0, 5, estimate, NULL).cost == 10);
  graph.cost[2][5] = graph.cost[5][2] = 0;
  // h(C) = 3 wäre für eine kostenlose Verbindung nach F zu hoch.
  assert(route_astar(&graph, 0, 5, estimate, NULL).status == ROUTE_INVALID);
  assert(route_astar(&graph, 0, 5, (int[GN]){0}, NULL).cost == 4);
  pruefe_weg(&graph, 5, 4, (int[]){0, 2, 5}, 3);
  for (int i = 0; i < GN; ++i) graph.cost[i][5] = graph.cost[5][i] = ROUTE_NO_EDGE;
  RouteResult weg = route_dijkstra(&graph, 0, 5, NULL);
  assert(route_astar(&graph, 0, 5, estimate, NULL).status == ROUTE_UNREACHABLE);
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
  puts("AMR: 256 Sperrkombinationen mit Floyd-Warshall abgeglichen.");
  return 0;
}
