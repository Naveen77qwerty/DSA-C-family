#include <stdio.h>

typedef struct {
  int weight, value;
} Item;

typedef struct {
  int level, profit, weight;
  float bound;
} Node;

Item items[100];
int n;

void sortItems() {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      float r1 = (float)items[j].value / items[j].weight;
      float r2 = (float)items[j + 1].value / items[j + 1].weight;
      if (r1 < r2) {
        Item temp = items[j];
        items[j] = items[j + 1];
        items[j + 1] = temp;
      }
    }
  }
}

float bound(Node u, int capacity) {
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

int knapsack(int capacity) {
  sortItems();

  Node queue[100000];
  int front = 0, rear = 0;

  Node v = {-1, 0, 0, 0};
  queue[rear++] = v;

  int maxProfit = 0;

  while (front < rear) {
    v = queue[front++];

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

    u.bound = bound(u, capacity);
    if (u.bound > maxProfit) {
      queue[rear++] = u;
    }

    u.weight = v.weight;
    u.profit = v.profit;
    u.bound = bound(u, capacity);
    if (u.bound > maxProfit) {
      queue[rear++] = u;
    }
  }

  return maxProfit;
}

int main() {
  Item initial[] = {{10, 60}, {20, 100}, {30, 120}};
  n = sizeof(initial) / sizeof(initial[0]);

  for (int i = 0; i < n; i++) {
    items[i] = initial[i];
  }

  int capacity = 50;

  printf("Maximum profit: %d\n", knapsack(capacity));

  return 0;
}
