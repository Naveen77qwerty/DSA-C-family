#include <iostream>
#include <vector>
using namespace std;

int V = 4;

bool isSafe(int v, vector<vector<int>> &graph, vector<int> &color, int c) {
  for (int i = 0; i < V; i++) {
    if (graph[v][i] && color[i] == c) {
      return false;
    }
  }

  return true;
}

bool graphColoring(vector<vector<int>> &graph, int m, vector<int> &color, int v) {
  if (v == V) {
    return true;
  }

  for (int c = 1; c <= m; c++) {
    if (isSafe(v, graph, color, c)) {
      color[v] = c;

      if (graphColoring(graph, m, color, v + 1)) {
        return true;
      }

      color[v] = 0;
    }
  }

  return false;
}

void printSolution(vector<int> &color) {
  for (int i = 0; i < V; i++) {
    cout << "Vertex " << i << " ---> Color " << color[i] << endl;
  }
}

int main() {
  vector<vector<int>> graph = {
    {0, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 0, 1, 0}
  };

  int m = 3;
  vector<int> color(V, 0);

  if (graphColoring(graph, m, color, 0)) {
    printSolution(color);
  } else {
    cout << "No solution exists with " << m << " colors" << endl;
  }

  return 0;
}
