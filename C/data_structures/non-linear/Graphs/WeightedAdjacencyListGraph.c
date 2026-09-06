#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

struct AdjNode {
  int vertex; 
  int weight;
  struct AdjNode *next;
};

struct Graph {
  int numVertices;
  struct AdjNode *adjLists[MAX_VERTICES];
};

struct AdjNode *createAdjNode(int vertex, int weight) {
  struct AdjNode *node = (struct AdjNode *)malloc(sizeof(struct AdjNode));
  node->vertex = vertex;
  node->weight = weight;
  node->next = NULL;
  return node;
}

struct Graph *createGraph(int numVertices) {
  struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
  graph->numVertices = numVertices;
  for (int i = 0; i < numVertices; i++)
    graph->adjLists[i] = NULL;
  return graph;
}

void addEdge(struct Graph *graph, int src, int dest, int weight) {
  struct AdjNode *node = createAdjNode(dest, weight);
  node->next = graph->adjLists[src];
  graph->adjLists[src] = node;

  node = createAdjNode(src, weight);
  node->next = graph->adjLists[dest];
  graph->adjLists[dest] = node;
}

void display(struct Graph *graph) {
  for (int i = 0; i < graph->numVertices; i++) {
    printf("%d: ", i);
    struct AdjNode *temp = graph->adjLists[i];
    while (temp != NULL) {
      printf("(%d, %d) ", temp->vertex, temp->weight);
      temp = temp->next;
    }
    printf("\n");
  }
}
