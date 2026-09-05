#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ORDER 4 // Max children per internal node (max keys = ORDER-1)

struct BPlusTreeNode {
  int keys[ORDER - 1];
  struct BPlusTreeNode *children[ORDER]; // used by internal nodes
  struct BPlusTreeNode *next;            // leaf chain, used by leaf nodes
  int numKeys;
  bool isLeaf;
};

struct BPlusTreeNode *createNode(bool isLeaf) {
  struct BPlusTreeNode *node =
      (struct BPlusTreeNode *)malloc(sizeof(struct BPlusTreeNode));
  node->isLeaf = isLeaf;
  node->numKeys = 0;
  node->next = NULL;
  for (int i = 0; i < ORDER; i++)
    node->children[i] = NULL;
  return node;
}

struct BPlusTreeNode *findLeaf(struct BPlusTreeNode *root, int key) {
  struct BPlusTreeNode *curr = root;
  while (!curr->isLeaf) {
    int i = 0;
    while (i < curr->numKeys && key >= curr->keys[i])
      i++;
    curr = curr->children[i];
  }
  return curr;
}

bool search(struct BPlusTreeNode *root, int key) {
  if (root == NULL)
    return false;

  struct BPlusTreeNode *leaf = findLeaf(root, key);
  for (int i = 0; i < leaf->numKeys; i++)
    if (leaf->keys[i] == key)
      return true;
  return false;
}

// Inserts `key` (with right child `right`) into `node`, which is known to
// have room. Assumes `node` is an internal node.
void insertIntoNode(struct BPlusTreeNode *node, int index, int key,
                     struct BPlusTreeNode *right) {
  for (int i = node->numKeys; i > index; i--)
    node->keys[i] = node->keys[i - 1];
  for (int i = node->numKeys + 1; i > index + 1; i--)
    node->children[i] = node->children[i - 1];

  node->keys[index] = key;
  node->children[index + 1] = right;
  node->numKeys++;
}

struct BPlusTreeNode *splitInternal(struct BPlusTreeNode *node, int *upKey) {
  int mid = node->numKeys / 2;
  *upKey = node->keys[mid];

  struct BPlusTreeNode *right = createNode(false);
  right->numKeys = node->numKeys - mid - 1;

  for (int i = 0; i < right->numKeys; i++)
    right->keys[i] = node->keys[mid + 1 + i];
  for (int i = 0; i <= right->numKeys; i++)
    right->children[i] = node->children[mid + 1 + i];

  node->numKeys = mid;
  return right;
}

struct BPlusTreeNode *splitLeaf(struct BPlusTreeNode *leaf) {
  int mid = (ORDER - 1 + 1) / 2;

  struct BPlusTreeNode *right = createNode(true);
  right->numKeys = leaf->numKeys - mid;

  for (int i = 0; i < right->numKeys; i++)
    right->keys[i] = leaf->keys[mid + i];

  leaf->numKeys = mid;
  right->next = leaf->next;
  leaf->next = right;
  return right;
}

// Recursively inserts `key` into the subtree rooted at `node`, which sits on
// the path found for `key`. If `node` overflows, splits it and reports the
// key/child pair that must be pushed up to the caller via `promotedKey` /
// `promotedRight` (returns true when a promotion happened).
bool insertRec(struct BPlusTreeNode *node, int key, int *promotedKey,
               struct BPlusTreeNode **promotedRight) {
  if (node->isLeaf) {
    int i = node->numKeys - 1;
    while (i >= 0 && node->keys[i] > key) {
      node->keys[i + 1] = node->keys[i];
      i--;
    }
    node->keys[i + 1] = key;
    node->numKeys++;

    if (node->numKeys < ORDER)
      return false;

    struct BPlusTreeNode *right = splitLeaf(node);
    *promotedKey = right->keys[0];
    *promotedRight = right;
    return true;
  }

  int i = 0;
  while (i < node->numKeys && key >= node->keys[i])
    i++;

  int childKey;
  struct BPlusTreeNode *childRight;
  bool childSplit = insertRec(node->children[i], key, &childKey, &childRight);

  if (!childSplit)
    return false;

  insertIntoNode(node, i, childKey, childRight);

  if (node->numKeys < ORDER)
    return false;

  struct BPlusTreeNode *right = splitInternal(node, promotedKey);
  *promotedRight = right;
  return true;
}

struct BPlusTreeNode *insert(struct BPlusTreeNode *root, int key) {
  if (root == NULL) {
    root = createNode(true);
    root->keys[0] = key;
    root->numKeys = 1;
    return root;
  }

  int promotedKey;
  struct BPlusTreeNode *promotedRight;
  bool split = insertRec(root, key, &promotedKey, &promotedRight);

  if (split) {
    struct BPlusTreeNode *newRoot = createNode(false);
    newRoot->keys[0] = promotedKey;
    newRoot->children[0] = root;
    newRoot->children[1] = promotedRight;
    newRoot->numKeys = 1;
    root = newRoot;
  }

  return root;
}

// In-order traversal following the leaf chain, which holds every key.
void traverseLeaves(struct BPlusTreeNode *root) {
  if (root == NULL)
    return;

  struct BPlusTreeNode *leaf = root;
  while (!leaf->isLeaf)
    leaf = leaf->children[0];

  while (leaf != NULL) {
    for (int i = 0; i < leaf->numKeys; i++)
      printf("%d ", leaf->keys[i]);
    leaf = leaf->next;
  }
  printf("\n");
}

void rangeQuery(struct BPlusTreeNode *root, int low, int high) {
  if (root == NULL)
    return;

  struct BPlusTreeNode *leaf = findLeaf(root, low);
  while (leaf != NULL) {
    for (int i = 0; i < leaf->numKeys; i++)
      if (leaf->keys[i] >= low && leaf->keys[i] <= high)
        printf("%d ", leaf->keys[i]);
    leaf = leaf->next;
  }
  printf("\n");
}
