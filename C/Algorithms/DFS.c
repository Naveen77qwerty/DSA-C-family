#include <stdbool.h>
#include <stdio.h>

#include "../../data_structures/non-linear/Graphs/AdjacencyListGraph.c"

void DFSUtil(struct Graph *graph, int vertex, bool *visited) {
  visited[vertex] = true;
  printf("%d ", vertex);

  struct AdjNode *temp = graph->adjLists[vertex];
  while (temp != NULL) {
    if (!visited[temp->vertex])
      DFSUtil(graph, temp->vertex, visited);
    temp = temp->next;
  }
}

void DFS(struct Graph *graph, int start) {
  bool visited[MAX_VERTICES] = {false};
  DFSUtil(graph, start, visited);
  printf("\n");
}
