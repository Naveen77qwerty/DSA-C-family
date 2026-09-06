#include <stdio.h>
#include <stdlib.h>

#include "../../data_structures/non-linear/Graphs/WeightedGraph.c"

int find(int parent[], int i) {
  while (parent[i] != i)
    i = parent[i];
  return i;
}

void unionSets(int parent[], int rank[], int x, int y) {
  if (rank[x] < rank[y]) {
    parent[x] = y;
  } else if (rank[x] > rank[y]) {
    parent[y] = x;
  } else {
    parent[y] = x;
    rank[x]++;
  }
}

void boruvka(struct Graph *graph) {
  int parent[MAX_VERTICES], rank[MAX_VERTICES];
  for (int i = 0; i < graph->numVertices; i++) {
    parent[i] = i;
    rank[i] = 0;
  }

  int numComponents = graph->numVertices;
  int totalWeight = 0;

  while (numComponents > 1) {
    int cheapest[MAX_VERTICES];
    for (int i = 0; i < graph->numVertices; i++)
      cheapest[i] = -1;

    for (int i = 0; i < graph->numEdges; i++) {
      struct Edge e = graph->edges[i];
      int set1 = find(parent, e.src);
      int set2 = find(parent, e.dest);

      if (set1 == set2)
        continue;

      if (cheapest[set1] == -1 || graph->edges[cheapest[set1]].weight > e.weight)
        cheapest[set1] = i;
      if (cheapest[set2] == -1 || graph->edges[cheapest[set2]].weight > e.weight)
        cheapest[set2] = i;
    }

    for (int i = 0; i < graph->numVertices; i++) {
      if (cheapest[i] == -1)
        continue;

      struct Edge e = graph->edges[cheapest[i]];
      int set1 = find(parent, e.src);
      int set2 = find(parent, e.dest);

      if (set1 != set2) {
        printf("%d - %d : %d\n", e.src, e.dest, e.weight);
        totalWeight += e.weight;
        unionSets(parent, rank, set1, set2);
        numComponents--;
      }
    }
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

  boruvka(graph);
  return 0;
}
