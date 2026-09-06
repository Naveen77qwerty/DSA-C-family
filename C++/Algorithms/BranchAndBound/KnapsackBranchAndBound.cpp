#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Item {
  int weight, value;
};

struct Node {
  int level, profit, weight;
  float bound;
};

float bound(Node u, int n, int capacity, vector<Item> &items) {
  if (u.weight >= capacity) {
    return 0;
  }

  float profitBound = u.profit;
  int j = u.level + 1;
  int totWeight = u.weight;

  while (j < n && totWeight + items[j].weight <= capacity) {
    totWeight += items[j].weight;
    profitBound += items[j].value;
    j++;
  }

  if (j < n) {
    profitBound += (capacity - totWeight) * ((float)items[j].value / items[j].weight);
  }

  return profitBound;
}

int knapsack(vector<Item> items, int capacity) {
  int n = items.size();

  sort(items.begin(), items.end(), [](Item &a, Item &b) {
    return (float)a.value / a.weight > (float)b.value / b.weight;
  });

  queue<Node> q;
  Node v = {-1, 0, 0, 0};
  q.push(v);

  int maxProfit = 0;

  while (!q.empty()) {
    v = q.front();
    q.pop();

    if (v.level == n - 1) {
      continue;
    }

    Node u;
    u.level = v.level + 1;

    u.weight = v.weight + items[u.level].weight;
    u.profit = v.profit + items[u.level].value;

    if (u.weight <= capacity && u.profit > maxProfit) {
      maxProfit = u.profit;
    }

    u.bound = bound(u, n, capacity, items);
    if (u.bound > maxProfit) {
      q.push(u);
    }

    u.weight = v.weight;
    u.profit = v.profit;
    u.bound = bound(u, n, capacity, items);
    if (u.bound > maxProfit) {
      q.push(u);
    }
  }

  return maxProfit;
}

int main() {
  vector<Item> items = {{10, 60}, {20, 100}, {30, 120}};
  int capacity = 50;

  cout << "Maximum profit: " << knapsack(items, capacity) << endl;

  return 0;
}
