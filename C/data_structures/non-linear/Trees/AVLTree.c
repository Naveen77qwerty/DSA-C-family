#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  int height;
  struct Node *left, *right;
};

struct Node *createNode(int data) {
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));
  node->data = data;
  node->height = 1;
  node->left = node->right = NULL;
  return node;
}

int max(int a, int b) { return a > b ? a : b; }

int height(struct Node *node) { return node == NULL ? 0 : node->height; }

int getBalance(struct Node *node) {
  return node == NULL ? 0 : height(node->left) - height(node->right);
}

void updateHeight(struct Node *node) {
  node->height = 1 + max(height(node->left), height(node->right));
}

struct Node *rotateRight(struct Node *y) {
  struct Node *x = y->left;
  struct Node *t2 = x->right;

  x->right = y;
  y->left = t2;

  updateHeight(y);
  updateHeight(x);
  return x;
}

struct Node *rotateLeft(struct Node *x) {
  struct Node *y = x->right;
  struct Node *t2 = y->left;

  y->left = x;
  x->right = t2;

  updateHeight(x);
  updateHeight(y);
  return y;
}

struct Node *rebalance(struct Node *node) {
  updateHeight(node);
  int balance = getBalance(node);

  if (balance > 1 && getBalance(node->left) >= 0)
    return rotateRight(node);

  if (balance > 1 && getBalance(node->left) < 0) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  }

  if (balance < -1 && getBalance(node->right) <= 0)
    return rotateLeft(node);

  if (balance < -1 && getBalance(node->right) > 0) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }

  return node;
}

struct Node *insert(struct Node *node, int data) {
  if (node == NULL)
    return createNode(data);

  if (data < node->data)
    node->left = insert(node->left, data);
  else if (data > node->data)
    node->right = insert(node->right, data);
  else
    return node;

  return rebalance(node);
}

struct Node *findMin(struct Node *node) {
  while (node != NULL && node->left != NULL)
    node = node->left;
  return node;
}

struct Node *deleteNode(struct Node *root, int key) {
  if (root == NULL)
    return NULL;

  if (key < root->data) {
    root->left = deleteNode(root->left, key);
  } else if (key > root->data) {
    root->right = deleteNode(root->right, key);
  } else {
    if (root->left == NULL || root->right == NULL) {
      struct Node *temp = root->left ? root->left : root->right;
      free(root);
      return temp;
    }

    struct Node *successor = findMin(root->right);
    root->data = successor->data;
    root->right = deleteNode(root->right, successor->data);
  }

  return rebalance(root);
}

struct Node *search(struct Node *root, int key) {
  if (root == NULL || root->data == key)
    return root;

  if (key < root->data)
    return search(root->left, key);
  return search(root->right, key);
}

void inorder(struct Node *root) {
  if (root == NULL)
    return;
  inorder(root->left);
  printf("%d ", root->data);
  inorder(root->right);
}

void preorder(struct Node *root) {
  if (root == NULL)
    return;
  printf("%d ", root->data);
  preorder(root->left);
  preorder(root->right);
}
