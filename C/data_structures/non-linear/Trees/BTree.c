#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define T 3 // Minimum degree (max keys = 2T-1, min keys = T-1)

struct BTreeNode {
  int keys[2 * T - 1];
  struct BTreeNode *children[2 * T];
  int numKeys;
  bool isLeaf;
};

struct BTreeNode *createNode(bool isLeaf) {
  struct BTreeNode *node = (struct BTreeNode *)malloc(sizeof(struct BTreeNode));
  node->isLeaf = isLeaf;
  node->numKeys = 0;
  for (int i = 0; i < 2 * T; i++)
    node->children[i] = NULL;
  return node;
}

void traverse(struct BTreeNode *root) {
  if (root == NULL)
    return;
  int i;
  for (i = 0; i < root->numKeys; i++) {
    if (!root->isLeaf)
      traverse(root->children[i]);
    printf("%d ", root->keys[i]);
  }
  if (!root->isLeaf)
    traverse(root->children[i]);
}

struct BTreeNode *search(struct BTreeNode *root, int key) {
  if (root == NULL)
    return NULL;

  int i = 0;
  while (i < root->numKeys && key > root->keys[i])
    i++;

  if (i < root->numKeys && root->keys[i] == key)
    return root;

  if (root->isLeaf)
    return NULL;

  return search(root->children[i], key);
}

void splitChild(struct BTreeNode *parent, int index, struct BTreeNode *child) {
  struct BTreeNode *sibling = createNode(child->isLeaf);
  sibling->numKeys = T - 1;

  for (int i = 0; i < T - 1; i++)
    sibling->keys[i] = child->keys[i + T];

  if (!child->isLeaf)
    for (int i = 0; i < T; i++)
      sibling->children[i] = child->children[i + T];

  child->numKeys = T - 1;

  for (int i = parent->numKeys; i >= index + 1; i--)
    parent->children[i + 1] = parent->children[i];
  parent->children[index + 1] = sibling;

  for (int i = parent->numKeys - 1; i >= index; i--)
    parent->keys[i + 1] = parent->keys[i];
  parent->keys[index] = child->keys[T - 1];

  parent->numKeys++;
}

void insertNonFull(struct BTreeNode *node, int key) {
  int i = node->numKeys - 1;

  if (node->isLeaf) {
    while (i >= 0 && node->keys[i] > key) {
      node->keys[i + 1] = node->keys[i];
      i--;
    }
    node->keys[i + 1] = key;
    node->numKeys++;
  } else {
    while (i >= 0 && node->keys[i] > key)
      i--;
    i++;

    if (node->children[i]->numKeys == 2 * T - 1) {
      splitChild(node, i, node->children[i]);
      if (node->keys[i] < key)
        i++;
    }
    insertNonFull(node->children[i], key);
  }
}

struct BTreeNode *insert(struct BTreeNode *root, int key) {
  if (root == NULL) {
    root = createNode(true);
    root->keys[0] = key;
    root->numKeys = 1;
    return root;
  }

  if (root->numKeys == 2 * T - 1) {
    struct BTreeNode *newRoot = createNode(false);
    newRoot->children[0] = root;
    splitChild(newRoot, 0, root);

    int i = (newRoot->keys[0] < key) ? 1 : 0;
    insertNonFull(newRoot->children[i], key);
    return newRoot;
  }

  insertNonFull(root, key);
  return root;
}

int findKey(struct BTreeNode *node, int key) {
  int index = 0;
  while (index < node->numKeys && node->keys[index] < key)
    index++;
  return index;
}

int getPredecessor(struct BTreeNode *node, int index) {
  struct BTreeNode *curr = node->children[index];
  while (!curr->isLeaf)
    curr = curr->children[curr->numKeys];
  return curr->keys[curr->numKeys - 1];
}

int getSuccessor(struct BTreeNode *node, int index) {
  struct BTreeNode *curr = node->children[index + 1];
  while (!curr->isLeaf)
    curr = curr->children[0];
  return curr->keys[0];
}

void merge(struct BTreeNode *node, int index) {
  struct BTreeNode *child = node->children[index];
  struct BTreeNode *sibling = node->children[index + 1];

  child->keys[T - 1] = node->keys[index];
  for (int i = 0; i < sibling->numKeys; i++)
    child->keys[i + T] = sibling->keys[i];

  if (!child->isLeaf)
    for (int i = 0; i <= sibling->numKeys; i++)
      child->children[i + T] = sibling->children[i];

  for (int i = index + 1; i < node->numKeys; i++)
    node->keys[i - 1] = node->keys[i];
  for (int i = index + 2; i <= node->numKeys; i++)
    node->children[i - 1] = node->children[i];

  child->numKeys += sibling->numKeys + 1;
  node->numKeys--;
  free(sibling);
}

void borrowFromPrev(struct BTreeNode *node, int index) {
  struct BTreeNode *child = node->children[index];
  struct BTreeNode *sibling = node->children[index - 1];

  for (int i = child->numKeys - 1; i >= 0; i--)
    child->keys[i + 1] = child->keys[i];
  if (!child->isLeaf)
    for (int i = child->numKeys; i >= 0; i--)
      child->children[i + 1] = child->children[i];

  child->keys[0] = node->keys[index - 1];
  if (!child->isLeaf)
    child->children[0] = sibling->children[sibling->numKeys];

  node->keys[index - 1] = sibling->keys[sibling->numKeys - 1];

  child->numKeys++;
  sibling->numKeys--;
}

void borrowFromNext(struct BTreeNode *node, int index) {
  struct BTreeNode *child = node->children[index];
  struct BTreeNode *sibling = node->children[index + 1];

  child->keys[child->numKeys] = node->keys[index];
  if (!child->isLeaf)
    child->children[child->numKeys + 1] = sibling->children[0];

  node->keys[index] = sibling->keys[0];

  for (int i = 1; i < sibling->numKeys; i++)
    sibling->keys[i - 1] = sibling->keys[i];
  if (!sibling->isLeaf)
    for (int i = 1; i <= sibling->numKeys; i++)
      sibling->children[i - 1] = sibling->children[i];

  child->numKeys++;
  sibling->numKeys--;
}

void fill(struct BTreeNode *node, int index) {
  if (index != 0 && node->children[index - 1]->numKeys >= T) {
    borrowFromPrev(node, index);
  } else if (index != node->numKeys && node->children[index + 1]->numKeys >= T) {
    borrowFromNext(node, index);
  } else if (index != node->numKeys) {
    merge(node, index);
  } else {
    merge(node, index - 1);
  }
}

void removeFromLeaf(struct BTreeNode *node, int index) {
  for (int i = index + 1; i < node->numKeys; i++)
    node->keys[i - 1] = node->keys[i];
  node->numKeys--;
}

void removeKey(struct BTreeNode *node, int key);

void removeFromNonLeaf(struct BTreeNode *node, int index) {
  int key = node->keys[index];

  if (node->children[index]->numKeys >= T) {
    int pred = getPredecessor(node, index);
    node->keys[index] = pred;
    removeKey(node->children[index], pred);
  } else if (node->children[index + 1]->numKeys >= T) {
    int succ = getSuccessor(node, index);
    node->keys[index] = succ;
    removeKey(node->children[index + 1], succ);
  } else {
    merge(node, index);
    removeKey(node->children[index], key);
  }
}

void removeKey(struct BTreeNode *node, int key) {
  int index = findKey(node, key);

  if (index < node->numKeys && node->keys[index] == key) {
    if (node->isLeaf)
      removeFromLeaf(node, index);
    else
      removeFromNonLeaf(node, index);
  } else {
    if (node->isLeaf) {
      printf("Key %d not found\n", key);
      return;
    }

    bool isLastChild = (index == node->numKeys);

    if (node->children[index]->numKeys < T)
      fill(node, index);

    if (isLastChild && index > node->numKeys)
      removeKey(node->children[index - 1], key);
    else
      removeKey(node->children[index], key);
  }
}

struct BTreeNode *deleteKey(struct BTreeNode *root, int key) {
  if (root == NULL) {
    printf("Tree is empty\n");
    return NULL;
  }

  removeKey(root, key);

  if (root->numKeys == 0) {
    struct BTreeNode *oldRoot = root;
    root = root->isLeaf ? NULL : root->children[0];
    free(oldRoot);
  }

  return root;
}
