#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#include "../../data_structures/non-linear/Graphs/WeightedGraph.c"

void prim(struct Graph *graph) {
  bool visited[MAX_VERTICES] = {false};
  visited[0] = true;

  int totalWeight = 0;
  int edgeCount = 0;

  while (edgeCount < graph->numVertices - 1) {
    int minWeight = INT_MAX;
    int minSrc = -1, minDest = -1;

    for (int i = 0; i < graph->numEdges; i++) {
      struct Edge e = graph->edges[i];
      if (visited[e.src] != visited[e.dest] && e.weight < minWeight) {
        minWeight = e.weight;
        minSrc = visited[e.src] ? e.src : e.dest;
        minDest = visited[e.src] ? e.dest : e.src;
      }
    }

    if (minSrc == -1)
      break;

    printf("%d - %d : %d\n", minSrc, minDest, minWeight);
    visited[minDest] = true;
    totalWeight += minWeight;
    edgeCount++;
  }

  printf("Total weight: %d\n", totalWeight);
}

int main() {
  struct Graph *graph = createGraph(5);
  addEdge(graph, 0, 1, 2);
  addEdge(graph, 0, 3, 6);
  addEdge(graph, 1, 2, 3);
  addEdge(graph, 1, 3, 8);
  addEdge(graph, 1, 4, 5);
  addEdge(graph, 2, 4, 7);
  addEdge(graph, 3, 4, 9);

  prim(graph);
  return 0;
}
