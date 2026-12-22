// Fenwick Tree (Binary Indexed Tree).
// Stores partial sums so that both point updates and prefix-sum queries
// take O(log n), using far less code and memory than a segment tree.
// Slot i covers the range of (i & -i) elements ending at i - the lowest
// set bit of i says how many. Moving i += lowbit goes "up" to the next
// range that includes i; i -= lowbit goes "down" through the ranges that
// tile a prefix. 1-indexed internally; the API below is 0-indexed.
#include <stdio.h>
#include <stdlib.h>

struct Fenwick {
  int n;
  int *tree;
};

struct Fenwick *createFenwick(int n) {
  struct Fenwick *f = malloc(sizeof(struct Fenwick));
  f->n = n;
  f->tree = calloc(n + 1, sizeof(int));
  return f;
}

// add delta to element i
void update(struct Fenwick *f, int i, int delta) {
  for (i++; i <= f->n; i += i & -i)
    f->tree[i] += delta;
}

// sum of elements 0..i
int prefixSum(struct Fenwick *f, int i) {
  int sum = 0;
  for (i++; i > 0; i -= i & -i)
    sum += f->tree[i];
  return sum;
}

// sum of elements l..r inclusive
int rangeSum(struct Fenwick *f, int l, int r) {
  return prefixSum(f, r) - (l > 0 ? prefixSum(f, l - 1) : 0);
}

int main() {
  int arr[] = {3, 2, -1, 6, 5, 4, -3, 3, 7, 2};
  int n = sizeof(arr) / sizeof(arr[0]);

  struct Fenwick *f = createFenwick(n);
  for (int i = 0; i < n; i++)
    update(f, i, arr[i]);

  printf("Sum of [0..4]: %d\n", prefixSum(f, 4));
  printf("Sum of [2..6]: %d\n", rangeSum(f, 2, 6));

  update(f, 3, 4);  // arr[3]: 6 -> 10
  printf("After arr[3] += 4, sum of [2..6]: %d\n", rangeSum(f, 2, 6));

  free(f->tree);
  free(f);
  return 0;
}
