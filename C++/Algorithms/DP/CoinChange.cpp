#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int coinChange(vector<int> &coins, int amount) {
  vector<int> dp(amount + 1, INT_MAX);
  dp[0] = 0;

  for (int i = 1; i <= amount; i++) {
    for (int coin : coins) {
      if (coin <= i && dp[i - coin] != INT_MAX) {
        dp[i] = min(dp[i], dp[i - coin] + 1);
      }
    }
  }

  return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main() {
  vector<int> coins = {1, 3, 4};
  int amount = 6;

  int result = coinChange(coins, amount);

  if (result != -1) {
    cout << "Minimum coins required: " << result << endl;
  } else {
    cout << "No combination of coins can make the amount" << endl;
  }

  return 0;
}
