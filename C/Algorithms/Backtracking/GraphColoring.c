#include <stdio.h>

#define V 4

int isSafe(int v, int graph[][V], int color[], int c) {
  for (int i = 0; i < V; i++) {
    if (graph[v][i] && color[i] == c) {
      return 0;
    }
  }

  return 1;
}

int graphColoring(int graph[][V], int m, int color[], int v) {
  if (v == V) {
    return 1;
  }

  for (int c = 1; c <= m; c++) {
    if (isSafe(v, graph, color, c)) {
      color[v] = c;

      if (graphColoring(graph, m, color, v + 1)) {
        return 1;
      }

      color[v] = 0;
    }
  }

  return 0;
}

void printSolution(int color[]) {
  for (int i = 0; i < V; i++) {
    printf("Vertex %d ---> Color %d\n", i, color[i]);
  }
}

int main() {
  int graph[V][V] = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
  };

  int m = 3;
  int color[V] = {0};

  if (graphColoring(graph, m, color, 0)) {
    printSolution(color);
  } else {
    printf("No solution exists with %d colors\n", m);
  }

  return 0;
}
