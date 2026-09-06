#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

void coinChange(vector<int> &coins, int amount) {
    sort(coins.begin(), coins.end(), greater<int>());

    cout << "Coins used:" << endl;
    int coinCount = 0;

    for (size_t i = 0; i < coins.size() && amount > 0; i++) {
        while (coins[i] <= amount) {
            amount -= coins[i];
            cout << coins[i] << endl;
            coinCount++;
        }
    }

    if (amount > 0)
        cout << "No solution with given denominations" << endl;
    else
        cout << "Total coins: " << coinCount << endl;
}

int main() {
    vector<int> coins = {1, 2, 5, 10, 20, 50, 100};
    int amount = 93;

    coinChange(coins, amount);
    return 0;
}
