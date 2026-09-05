#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum Color { RED, BLACK };

struct Node {
  int data;
  enum Color color;
  struct Node *left, *right, *parent;
};

struct RBTree {
  struct Node *root;
  struct Node *nil; // sentinel: always BLACK, stands in for every leaf/NULL
};

struct RBTree *createTree() {
  struct RBTree *tree = (struct RBTree *)malloc(sizeof(struct RBTree));
  struct Node *nil = (struct Node *)malloc(sizeof(struct Node));
  nil->color = BLACK;
  nil->left = nil->right = nil->parent = nil;
  tree->nil = nil;
  tree->root = nil;
  return tree;
}

struct Node *createNode(struct RBTree *tree, int data) {
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));
  node->data = data;
  node->color = RED;
  node->left = node->right = node->parent = tree->nil;
  return node;
}

void leftRotate(struct RBTree *tree, struct Node *x) {
  struct Node *y = x->right;
  x->right = y->left;
  if (y->left != tree->nil)
    y->left->parent = x;

  y->parent = x->parent;
  if (x->parent == tree->nil)
    tree->root = y;
  else if (x == x->parent->left)
    x->parent->left = y;
  else
    x->parent->right = y;

  y->left = x;
  x->parent = y;
}

void rightRotate(struct RBTree *tree, struct Node *x) {
  struct Node *y = x->left;
  x->left = y->right;
  if (y->right != tree->nil)
    y->right->parent = x;

  y->parent = x->parent;
  if (x->parent == tree->nil)
    tree->root = y;
  else if (x == x->parent->right)
    x->parent->right = y;
  else
    x->parent->left = y;

  y->right = x;
  x->parent = y;
}

void insertFixup(struct RBTree *tree, struct Node *z) {
  while (z->parent->color == RED) {
    if (z->parent == z->parent->parent->left) {
      struct Node *uncle = z->parent->parent->right;
      if (uncle->color == RED) {
        z->parent->color = BLACK;
        uncle->color = BLACK;
        z->parent->parent->color = RED;
        z = z->parent->parent;
      } else {
        if (z == z->parent->right) {
          z = z->parent;
          leftRotate(tree, z);
        }
        z->parent->color = BLACK;
        z->parent->parent->color = RED;
        rightRotate(tree, z->parent->parent);
      }
    } else {
      struct Node *uncle = z->parent->parent->left;
      if (uncle->color == RED) {
        z->parent->color = BLACK;
        uncle->color = BLACK;
        z->parent->parent->color = RED;
        z = z->parent->parent;
      } else {
        if (z == z->parent->left) {
          z = z->parent;
          rightRotate(tree, z);
        }
        z->parent->color = BLACK;
        z->parent->parent->color = RED;
        leftRotate(tree, z->parent->parent);
      }
    }
  }
  tree->root->color = BLACK;
}

void insert(struct RBTree *tree, int data) {
  struct Node *z = createNode(tree, data);
  struct Node *y = tree->nil;
  struct Node *x = tree->root;

  while (x != tree->nil) {
    y = x;
    if (z->data < x->data)
      x = x->left;
    else if (z->data > x->data)
      x = x->right;
    else {
      free(z); // duplicate key, nothing to insert
      return;
    }
  }

  z->parent = y;
  if (y == tree->nil)
    tree->root = z;
  else if (z->data < y->data)
    y->left = z;
  else
    y->right = z;

  insertFixup(tree, z);
}

void transplant(struct RBTree *tree, struct Node *u, struct Node *v) {
  if (u->parent == tree->nil)
    tree->root = v;
  else if (u == u->parent->left)
    u->parent->left = v;
  else
    u->parent->right = v;
  v->parent = u->parent;
}

struct Node *minimum(struct RBTree *tree, struct Node *node) {
  while (node->left != tree->nil)
    node = node->left;
  return node;
}

void deleteFixup(struct RBTree *tree, struct Node *x) {
  while (x != tree->root && x->color == BLACK) {
    if (x == x->parent->left) {
      struct Node *sibling = x->parent->right;
      if (sibling->color == RED) {
        sibling->color = BLACK;
        x->parent->color = RED;
        leftRotate(tree, x->parent);
        sibling = x->parent->right;
      }
      if (sibling->left->color == BLACK && sibling->right->color == BLACK) {
        sibling->color = RED;
        x = x->parent;
      } else {
        if (sibling->right->color == BLACK) {
          sibling->left->color = BLACK;
          sibling->color = RED;
          rightRotate(tree, sibling);
          sibling = x->parent->right;
        }
        sibling->color = x->parent->color;
        x->parent->color = BLACK;
        sibling->right->color = BLACK;
        leftRotate(tree, x->parent);
        x = tree->root;
      }
    } else {
      struct Node *sibling = x->parent->left;
      if (sibling->color == RED) {
        sibling->color = BLACK;
        x->parent->color = RED;
        rightRotate(tree, x->parent);
        sibling = x->parent->left;
      }
      if (sibling->right->color == BLACK && sibling->left->color == BLACK) {
        sibling->color = RED;
        x = x->parent;
      } else {
        if (sibling->left->color == BLACK) {
          sibling->right->color = BLACK;
          sibling->color = RED;
          leftRotate(tree, sibling);
          sibling = x->parent->left;
        }
        sibling->color = x->parent->color;
        x->parent->color = BLACK;
        sibling->left->color = BLACK;
        rightRotate(tree, x->parent);
        x = tree->root;
      }
    }
  }
  x->color = BLACK;
}

struct Node *findNode(struct RBTree *tree, int key) {
  struct Node *node = tree->root;
  while (node != tree->nil && node->data != key) {
    if (key < node->data)
      node = node->left;
    else
      node = node->right;
  }
  return node == tree->nil ? NULL : node;
}

bool search(struct RBTree *tree, int key) { return findNode(tree, key) != NULL; }

void deleteKey(struct RBTree *tree, int key) {
  struct Node *z = findNode(tree, key);
  if (z == NULL) {
    printf("Key %d not found\n", key);
    return;
  }

  struct Node *y = z;
  struct Node *x;
  enum Color yOriginalColor = y->color;

  if (z->left == tree->nil) {
    x = z->right;
    transplant(tree, z, z->right);
  } else if (z->right == tree->nil) {
    x = z->left;
    transplant(tree, z, z->left);
  } else {
    y = minimum(tree, z->right);
    yOriginalColor = y->color;
    x = y->right;

    if (y->parent == z) {
      x->parent = y;
    } else {
      transplant(tree, y, y->right);
      y->right = z->right;
      y->right->parent = y;
    }

    transplant(tree, z, y);
    y->left = z->left;
    y->left->parent = y;
    y->color = z->color;
  }

  free(z);
  if (yOriginalColor == BLACK)
    deleteFixup(tree, x);
}

void inorder(struct RBTree *tree, struct Node *node) {
  if (node == tree->nil)
    return;
  inorder(tree, node->left);
  printf("%d(%s) ", node->data, node->color == RED ? "R" : "B");
  inorder(tree, node->right);
}
