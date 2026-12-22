// Disjoint Set (Union-Find) as a standalone data structure.
// Tracks a collection of non-overlapping sets. Each set is a tree whose
// root is its representative.
//   find  - walk up to the root; path compression re-points every vertex
//           on the way directly at the root so later finds are near O(1).
//   union - attach the shorter tree under the taller one (union by rank).
// With both tricks the cost per operation is O(alpha(n)), effectively
// constant (alpha is the inverse Ackermann function).
#include <stdio.h>
#include <stdlib.h>

struct DisjointSet {
  int *parent;
  int *rank;
  int count;  // number of separate sets currently
};

struct DisjointSet *createSet(int n) {
  struct DisjointSet *ds = malloc(sizeof(struct DisjointSet));
  ds->parent = malloc(n * sizeof(int));
  ds->rank = calloc(n, sizeof(int));
  ds->count = n;
  for (int i = 0; i < n; i++)
    ds->parent[i] = i;  // everyone starts as their own set
  return ds;
}

int find(struct DisjointSet *ds, int x) {
  if (ds->parent[x] != x)
    ds->parent[x] = find(ds, ds->parent[x]);  // path compression
  return ds->parent[x];
}

// returns 1 if a merge happened, 0 if they were already together
int unionSets(struct DisjointSet *ds, int x, int y) {
  int rx = find(ds, x), ry = find(ds, y);
  if (rx == ry)
    return 0;

  if (ds->rank[rx] < ds->rank[ry]) {
    ds->parent[rx] = ry;
  } else if (ds->rank[rx] > ds->rank[ry]) {
    ds->parent[ry] = rx;
  } else {
    ds->parent[ry] = rx;
    ds->rank[rx]++;
  }
  ds->count--;
  return 1;
}

int connected(struct DisjointSet *ds, int x, int y) {
  return find(ds, x) == find(ds, y);
}

void freeSet(struct DisjointSet *ds) {
  free(ds->parent);
  free(ds->rank);
  free(ds);
}

int main() {
  struct DisjointSet *ds = createSet(8);
  printf("Initial sets: %d\n", ds->count);

  unionSets(ds, 0, 1);
  unionSets(ds, 2, 3);
  unionSets(ds, 1, 3);  // now {0,1,2,3}
  unionSets(ds, 5, 6);

  printf("Sets after unions: %d\n", ds->count);
  printf("0 and 2 connected? %s\n", connected(ds, 0, 2) ? "yes" : "no");
  printf("0 and 5 connected? %s\n", connected(ds, 0, 5) ? "yes" : "no");
  printf("Union 0,3 again merges? %s\n", unionSets(ds, 0, 3) ? "yes" : "no");

  freeSet(ds);
  return 0;
}
