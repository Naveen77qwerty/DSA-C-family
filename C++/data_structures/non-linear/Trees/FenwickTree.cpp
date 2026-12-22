// Fenwick Tree (Binary Indexed Tree).
// Stores partial sums so that both point updates and prefix-sum queries
// take O(log n), using far less code and memory than a segment tree.
// Slot i covers the range of (i & -i) elements ending at i - the lowest
// set bit of i says how many. Moving i += lowbit goes "up" to the next
// range that includes i; i -= lowbit goes "down" through the ranges that
// tile a prefix. 1-indexed internally; the API below is 0-indexed.
#include <iostream>
#include <vector>
using namespace std;

class Fenwick {
    int n;
    vector<int> tree;

public:
    Fenwick(int n) : n(n), tree(n + 1, 0) {}

    // add delta to element i
    void update(int i, int delta) {
        for (i++; i <= n; i += i & -i)
            tree[i] += delta;
    }

    // sum of elements 0..i
    int prefixSum(int i) const {
        int sum = 0;
        for (i++; i > 0; i -= i & -i)
            sum += tree[i];
        return sum;
    }

    // sum of elements l..r inclusive
    int rangeSum(int l, int r) const {
        return prefixSum(r) - (l > 0 ? prefixSum(l - 1) : 0);
    }
};

int main() {
    vector<int> arr = {3, 2, -1, 6, 5, 4, -3, 3, 7, 2};
    int n = arr.size();

    Fenwick f(n);
    for (int i = 0; i < n; i++)
        f.update(i, arr[i]);

    cout << "Sum of [0..4]: " << f.prefixSum(4) << "\n";
    cout << "Sum of [2..6]: " << f.rangeSum(2, 6) << "\n";

    f.update(3, 4);  // arr[3]: 6 -> 10
    cout << "After arr[3] += 4, sum of [2..6]: " << f.rangeSum(2, 6) << "\n";
    return 0;
}
