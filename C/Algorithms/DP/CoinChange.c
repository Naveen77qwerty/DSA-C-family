#include <stdio.h>
#include <limits.h>

int min(int a, int b) {
  return a < b ? a : b;
}

int coinChange(int coins[], int n, int amount) {
  int dp[amount + 1];
  dp[0] = 0;

  for (int i = 1; i <= amount; i++) {
    dp[i] = INT_MAX;

    for (int j = 0; j < n; j++) {
      if (coins[j] <= i && dp[i - coins[j]] != INT_MAX) {
        dp[i] = min(dp[i], dp[i - coins[j]] + 1);
      }
    }
  }

  return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main() {
  int coins[] = {1, 3, 4};
  int n = sizeof(coins) / sizeof(coins[0]);
  int amount = 6;

  int result = coinChange(coins, n, amount);

  if (result != -1) {
    printf("Minimum coins required: %d\n", result);
  } else {
    printf("No combination of coins can make the amount\n");
  }

  return 0;
}
