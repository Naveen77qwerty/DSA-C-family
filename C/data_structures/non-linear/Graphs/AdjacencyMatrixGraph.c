#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

struct Graph {
  int numVertices;
  int matrix[MAX_VERTICES][MAX_VERTICES];
};

struct Graph *createGraph(int numVertices) {
  struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
  graph->numVertices = numVertices;
  for (int i = 0; i < numVertices; i++)
    for (int j = 0; j < numVertices; j++)
      graph->matrix[i][j] = 0;
  return graph;
}

void addEdge(struct Graph *graph, int src, int dest) {
  graph->matrix[src][dest] = 1;
  graph->matrix[dest][src] = 1;
}

void display(struct Graph *graph) {
  for (int i = 0; i < graph->numVertices; i++) {
    for (int j = 0; j < graph->numVertices; j++)
      printf("%d ", graph->matrix[i][j]);
    printf("\n");
  }
}
