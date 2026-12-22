// Segment Tree (range sum, point update).
// A binary tree where each node stores the sum of a contiguous slice of
// the array: the root covers everything, children cover the two halves,
// leaves cover single elements. Any range query is stitched together from
// O(log n) nodes, and a point update only touches the O(log n) nodes on
// the path from its leaf to the root. Build is O(n).
// Stored in a flat array: children of node i are 2i+1 and 2i+2.
#include <iostream>
#include <vector>
using namespace std;

class SegmentTree {
    int n;
    vector<int> tree;  // 4n slots always suffices

    void build(const vector<int> &arr, int node, int lo, int hi) {
        if (lo == hi) {
            tree[node] = arr[lo];
            return;
        }
        int mid = lo + (hi - lo) / 2;
        build(arr, 2 * node + 1, lo, mid);
        build(arr, 2 * node + 2, mid + 1, hi);
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    int query(int node, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l)
            return 0;  // no overlap
        if (l <= lo && hi <= r)
            return tree[node];  // fully inside the query
        int mid = lo + (hi - lo) / 2;
        return query(2 * node + 1, lo, mid, l, r) +
               query(2 * node + 2, mid + 1, hi, l, r);
    }

    void update(int node, int lo, int hi, int idx, int value) {
        if (lo == hi) {
            tree[node] = value;
            return;
        }
        int mid = lo + (hi - lo) / 2;
        if (idx <= mid)
            update(2 * node + 1, lo, mid, idx, value);
        else
            update(2 * node + 2, mid + 1, hi, idx, value);
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

public:
    SegmentTree(const vector<int> &arr) : n(arr.size()), tree(4 * arr.size(), 0) {
        build(arr, 0, 0, n - 1);
    }

    // sum over arr[l..r]
    int query(int l, int r) const { return query(0, 0, n - 1, l, r); }

    // set arr[idx] = value
    void update(int idx, int value) { update(0, 0, n - 1, idx, value); }
};

int main() {
    vector<int> arr = {1, 3, 5, 7, 9, 11};
    SegmentTree st(arr);

    cout << "Sum of [1..3]: " << st.query(1, 3) << "\n";
    cout << "Sum of [0..5]: " << st.query(0, 5) << "\n";

    st.update(2, 10);  // arr[2]: 5 -> 10
    cout << "After arr[2] = 10, sum of [1..3]: " << st.query(1, 3) << "\n";
    return 0;
}
