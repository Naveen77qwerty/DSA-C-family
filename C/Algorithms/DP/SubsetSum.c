#include <stdio.h>
#include <stdbool.h>

bool subsetSum(int set[], int n, int sum) {
  bool dp[n + 1][sum + 1];

  for (int i = 0; i <= n; i++) {
    dp[i][0] = true;
  }

  for (int j = 1; j <= sum; j++) {
    dp[0][j] = false;
  }

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= sum; j++) {
      if (set[i - 1] > j) {
        dp[i][j] = dp[i - 1][j];
      } else {
        dp[i][j] = dp[i - 1][j] || dp[i - 1][j - set[i - 1]];
      }
    }
  }

  return dp[n][sum];
}

int main() {
  int set[] = {3, 34, 4, 12, 5, 2};
  int n = sizeof(set) / sizeof(set[0]);
  int sum = 9;

  if (subsetSum(set, n, sum)) {
    printf("A subset with sum %d exists\n", sum);
  } else {
    printf("No subset with sum %d exists\n", sum);
  }

  return 0;
}
