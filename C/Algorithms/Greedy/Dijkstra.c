#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#include "../../data_structures/non-linear/Graphs/WeightedAdjacencyListGraph.c"

int minDistance(int dist[], bool visited[], int numVertices) {
  int min = INT_MAX, minIndex = -1;
  for (int v = 0; v < numVertices; v++) {
    if (!visited[v] && dist[v] <= min) {
      min = dist[v];
      minIndex = v;
    }
  }
  return minIndex;
}

void printSolution(int dist[], int numVertices) {
  printf("Vertex \t Distance from source\n");
  for (int i = 0; i < numVertices; i++)
    printf("%d \t %d\n", i, dist[i]);
}

void dijkstra(struct Graph *graph, int src) {
  int dist[MAX_VERTICES];
  bool visited[MAX_VERTICES];

  for (int i = 0; i < graph->numVertices; i++) {
    dist[i] = INT_MAX;
    visited[i] = false;
  }
  dist[src] = 0;

  for (int count = 0; count < graph->numVertices - 1; count++) {
    int u = minDistance(dist, visited, graph->numVertices);
    if (u == -1)
      break;
    visited[u] = true;

    struct AdjNode *temp = graph->adjLists[u];
    while (temp != NULL) {
      int v = temp->vertex;
      if (!visited[v] && dist[u] != INT_MAX && dist[u] + temp->weight < dist[v])
        dist[v] = dist[u] + temp->weight;
      temp = temp->next;
    }
  }

  printSolution(dist, graph->numVertices);
}
