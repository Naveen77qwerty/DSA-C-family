#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int N = 4;

struct Node {
  vector<int> assigned;
  vector<int> assignment;
  int level;
  int pairCost;
  int cost;
};

struct CompareNode {
  bool operator()(Node const &a, Node const &b) {
    return a.cost > b.cost;
  }
};

int calculateCost(vector<vector<int>> &costMatrix, int level, vector<int> &assigned) {
  int cost = 0;

  for (int i = level + 1; i < N; i++) {
    int minVal = INT_MAX;
    for (int j = 0; j < N; j++) {
      if (!assigned[j] && costMatrix[i][j] < minVal) {
        minVal = costMatrix[i][j];
      }
    }
    cost += minVal;
  }

  return cost;
}

Node newNode(vector<vector<int>> &costMatrix, Node &parent, int level, int jobID) {
  Node node;
  node.assigned = parent.assigned;
  node.assignment = parent.assignment;
  node.assigned[jobID] = 1;
  node.assignment[level] = jobID;

  node.level = level;
  node.pairCost = parent.pairCost + costMatrix[level][jobID];
  node.cost = node.pairCost + calculateCost(costMatrix, level, node.assigned);

  return node;
}

void jobAssignment(vector<vector<int>> &costMatrix) {
  priority_queue<Node, vector<Node>, CompareNode> pq;

  Node root;
  root.level = -1;
  root.pairCost = 0;
  root.assigned.assign(N, 0);
  root.assignment.assign(N, -1);
  root.cost = calculateCost(costMatrix, -1, root.assigned);

  pq.push(root);

  while (!pq.empty()) {
    Node min = pq.top();
    pq.pop();

    int level = min.level + 1;

    if (level == N) {
      cout << "Optimal cost: " << min.cost << endl;
      for (int i = 0; i < N; i++) {
        cout << "Worker " << i << " -> Job " << min.assignment[i] << endl;
      }
      return;
    }

    for (int j = 0; j < N; j++) {
      if (!min.assigned[j]) {
        pq.push(newNode(costMatrix, min, level, j));
      }
    }
  }
}

int main() {
  vector<vector<int>> costMatrix = {
    {9, 2, 7, 8},
    {6, 4, 3, 7},
    {5, 8, 1, 8},
    {7, 6, 9, 4}
  };

  jobAssignment(costMatrix);

  return 0;
}
