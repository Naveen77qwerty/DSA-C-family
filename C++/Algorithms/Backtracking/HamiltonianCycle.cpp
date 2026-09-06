#include <iostream>
#include <vector>
using namespace std;

int V = 5;

bool isSafe(int v, vector<vector<int>> &graph, vector<int> &path, int pos) {
  if (!graph[path[pos - 1]][v]) {
    return false;
  }

  for (int i = 0; i < pos; i++) {
    if (path[i] == v) {
      return false;
    }
  }

  return true;
}

bool hamCycle(vector<vector<int>> &graph, vector<int> &path, int pos) {
  if (pos == V) {
    return graph[path[pos - 1]][path[0]];
  }

  for (int v = 1; v < V; v++) {
    if (isSafe(v, graph, path, pos)) {
      path[pos] = v;

      if (hamCycle(graph, path, pos + 1)) {
        return true;
      }

      path[pos] = -1;
    }
  }

  return false;
}

void printSolution(vector<int> &path) {
  for (int i = 0; i < V; i++) {
    cout << path[i] << " ";
  }
  cout << path[0] << endl;
}

int main() {
  vector<vector<int>> graph = {
    {0, 1, 0, 1, 0},
    {1, 0, 1, 1, 1},
    {0, 1, 0, 0, 1},
    {1, 1, 0, 0, 1},
    {0, 1, 1, 1, 0}
  };

  vector<int> path(V, -1);
  path[0] = 0;

  if (hamCycle(graph, path, 1)) {
    printSolution(path);
  } else {
    cout << "No Hamiltonian cycle exists" << endl;
  }

  return 0;
}
