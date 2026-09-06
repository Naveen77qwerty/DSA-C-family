#include <stdio.h>
#include <string.h>

int min3(int a, int b, int c) {
  int m = a < b ? a : b;
  return m < c ? m : c;
}

int levenshtein(char *a, char *b) {
  int m = strlen(a), n = strlen(b);
  int dp[m + 1][n + 1];

  for (int i = 0; i <= m; i++)
    dp[i][0] = i;
  for (int j = 0; j <= n; j++)
    dp[0][j] = j;

  for (int i = 1; i <= m; i++) {
    for (int j = 1; j <= n; j++) {
      if (a[i - 1] == b[j - 1])
        dp[i][j] = dp[i - 1][j - 1];
      else
        dp[i][j] = 1 + min3(dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1]);
    }
  }

  return dp[m][n];
}

int main() {
  char a[] = "sunday";
  char b[] = "saturday";

  printf("Edit distance: %d\n", levenshtein(a, b));
  return 0;
}
