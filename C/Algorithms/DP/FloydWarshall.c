#include <stdio.h>

#define V 4
#define INF 99999

int min(int a, int b) {
  return a < b ? a : b;
}

void floydWarshall(int graph[][V]) {
  int dist[V][V];

  for (int i = 0; i < V; i++) {
    for (int j = 0; j < V; j++) {
      dist[i][j] = graph[i][j];
    }
  }

  for (int k = 0; k < V; k++) {
    for (int i = 0; i < V; i++) {
      for (int j = 0; j < V; j++) {
        if (dist[i][k] != INF && dist[k][j] != INF) {
          dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        }
      }
    }
  }

  for (int i = 0; i < V; i++) {
    for (int j = 0; j < V; j++) {
      if (dist[i][j] == INF) {
        printf("INF ");
      } else {
        printf("%d ", dist[i][j]);
      }
    }
    printf("\n");
  }
}

int main() {
  int graph[V][V] = {
    {0, 5, INF, 10},
    {INF, 0, 3, INF},
    {INF, INF, 0, 1},
    {INF, INF, INF, 0}
  };

  floydWarshall(graph);

  return 0;
}
