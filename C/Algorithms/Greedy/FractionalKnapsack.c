#include <stdio.h>
#include <stdlib.h>

struct Item {
  int weight, value;
};

int compareItems(const void *a, const void *b) {
  struct Item *itemA = (struct Item *)a;
  struct Item *itemB = (struct Item *)b;
  double ratioA = (double)itemA->value / itemA->weight;
  double ratioB = (double)itemB->value / itemB->weight;
  if (ratioB > ratioA)
    return 1;
  if (ratioB < ratioA)
    return -1;
  return 0;
}

double fractionalKnapsack(struct Item items[], int n, int capacity) {
  qsort(items, n, sizeof(struct Item), compareItems);

  double totalValue = 0;
  int remaining = capacity;

  for (int i = 0; i < n && remaining > 0; i++) {
    if (items[i].weight <= remaining) {
      totalValue += items[i].value;
      remaining -= items[i].weight;
    } else {
      totalValue += items[i].value * ((double)remaining / items[i].weight);
      remaining = 0;
    }
  }

  return totalValue;
}

int main() {
  struct Item items[] = {{10, 60}, {20, 100}, {30, 120}};
  int n = sizeof(items) / sizeof(items[0]);
  int capacity = 50;

  printf("Maximum value: %.2f\n", fractionalKnapsack(items, n, capacity));
  return 0;
}
