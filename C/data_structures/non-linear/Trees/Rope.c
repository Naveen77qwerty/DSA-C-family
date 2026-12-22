// Rope.
// A binary tree that stores a long string as pieces. Leaves hold short
// chunks of text; each internal node stores the "weight" = total length of
// its LEFT subtree, which is enough to navigate by index.
// Why bother: with a plain array, inserting into / splitting / joining a
// huge string copies everything (O(n)). A rope concatenates by creating
// one new node (O(1)) and splits by cutting a path (O(log n) on a
// balanced rope). Text editors use this idea for large documents.
// This demo does not rebalance, so the log n bounds assume a balanced tree.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Rope {
  struct Rope *left, *right;
  char *text;  // set only on leaves
  int weight;  // leaf: its length; internal: length of the left subtree
};

struct Rope *leaf(const char *s, int len) {
  struct Rope *r = calloc(1, sizeof(struct Rope));
  r->text = malloc(len + 1);
  memcpy(r->text, s, len);
  r->text[len] = '\0';
  r->weight = len;
  return r;
}

int isLeaf(struct Rope *r) { return r->text != NULL; }

int length(struct Rope *r) {
  if (!r)
    return 0;
  return isLeaf(r) ? r->weight : r->weight + length(r->right);
}

struct Rope *concat(struct Rope *a, struct Rope *b) {
  if (!a)
    return b;
  if (!b)
    return a;
  struct Rope *r = calloc(1, sizeof(struct Rope));
  r->left = a;
  r->right = b;
  r->weight = length(a);
  return r;
}

char charAt(struct Rope *r, int i) {
  while (!isLeaf(r)) {
    if (i < r->weight) {
      r = r->left;
    } else {
      i -= r->weight;
      r = r->right;
    }
  }
  return r->text[i];
}

// split into [0, i) and [i, end); either side may be NULL
void split(struct Rope *r, int i, struct Rope **outLeft, struct Rope **outRight) {
  if (!r) {
    *outLeft = *outRight = NULL;
  } else if (isLeaf(r)) {
    if (i <= 0) {
      *outLeft = NULL;
      *outRight = r;
    } else if (i >= r->weight) {
      *outLeft = r;
      *outRight = NULL;
    } else {
      *outLeft = leaf(r->text, i);
      *outRight = leaf(r->text + i, r->weight - i);
      free(r->text);
      free(r);
    }
  } else if (i < r->weight) {  // cut falls in the left subtree
    struct Rope *a, *b;
    split(r->left, i, &a, &b);
    *outLeft = a;
    *outRight = concat(b, r->right);
    free(r);
  } else {  // cut falls at or after the left subtree's end
    struct Rope *a, *b;
    split(r->right, i - r->weight, &a, &b);
    *outLeft = concat(r->left, a);
    *outRight = b;
    free(r);
  }
}

struct Rope *insert(struct Rope *r, int i, const char *s) {
  struct Rope *a, *b;
  split(r, i, &a, &b);
  return concat(concat(a, leaf(s, strlen(s))), b);
}

// removes [i, i+len)
struct Rope *erase(struct Rope *r, int i, int len) {
  struct Rope *a, *b, *mid, *c;
  split(r, i, &a, &b);
  split(b, len, &mid, &c);
  // discard the middle piece
  void freeRope(struct Rope *);
  freeRope(mid);
  return concat(a, c);
}

void freeRope(struct Rope *r) {
  if (!r)
    return;
  freeRope(r->left);
  freeRope(r->right);
  free(r->text);
  free(r);
}

void print(struct Rope *r) {
  if (!r)
    return;
  if (isLeaf(r)) {
    printf("%s", r->text);
  } else {
    print(r->left);
    print(r->right);
  }
}

int main() {
  struct Rope *r = concat(leaf("Hello, ", 7), leaf("world", 5));
  printf("Rope: ");
  print(r);
  printf("\nLength: %d, char at 7: %c\n", length(r), charAt(r, 7));

  r = insert(r, 5, " there");
  printf("After insert: ");
  print(r);

  r = erase(r, 5, 6);
  printf("\nAfter erase:  ");
  print(r);
  printf("\n");

  freeRope(r);
  return 0;
}
