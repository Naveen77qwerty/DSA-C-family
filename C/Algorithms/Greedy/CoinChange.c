#include <stdio.h>
#include <stdlib.h>

int compareDesc(const void *a, const void *b) {
  return *(int *)b - *(int *)a;
}

void coinChange(int coins[], int n, int amount) {
  qsort(coins, n, sizeof(int), compareDesc);

  printf("Coins used:\n");
  int coinCount = 0;

  for (int i = 0; i < n && amount > 0; i++) {
    while (coins[i] <= amount) {
      amount -= coins[i];
      printf("%d\n", coins[i]);
      coinCount++;
    }
  }

  if (amount > 0)
    printf("No solution with given denominations\n");
  else
    printf("Total coins: %d\n", coinCount);
}

int main() {
  int coins[] = {1, 2, 5, 10, 20, 50, 100};
  int n = sizeof(coins) / sizeof(coins[0]);
  int amount = 93;

  coinChange(coins, n, amount);
  return 0;
}
