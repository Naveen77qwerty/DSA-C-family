#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
  int data;
  struct TreeNode *left, *right;
};

struct PriorityQueue {
  struct TreeNode *root;
};

void initQueue(struct PriorityQueue *pq) { pq->root = NULL; }

bool isEmpty(struct PriorityQueue *pq) { return pq->root == NULL; }

struct TreeNode *newNode(int data) {
  struct TreeNode *node = (struct TreeNode *)malloc(sizeof(struct TreeNode));
  node->data = data;
  node->left = node->right = NULL;
  return node;
}

struct TreeNode *insertNode(struct TreeNode *node, int data) {
  if (node == NULL)
    return newNode(data);

  if (data < node->data)
    node->left = insertNode(node->left, data);
  else
    node->right = insertNode(node->right, data);

  return node;
}

void insert(struct PriorityQueue *pq, int data) {
  pq->root = insertNode(pq->root, data);
}

struct TreeNode *findMax(struct TreeNode *node) {
  while (node != NULL && node->right != NULL)
    node = node->right;
  return node;
}

struct TreeNode *deleteMax(struct TreeNode *node) {
  if (node->right == NULL) {
    struct TreeNode *left = node->left;
    free(node);
    return left;
  }
  node->right = deleteMax(node->right);
  return node;
}

int peekMax(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return -1;
  }
  return findMax(pq->root)->data;
}

int extractMax(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return -1;
  }
  int maxValue = findMax(pq->root)->data;
  pq->root = deleteMax(pq->root);
  return maxValue;
}

void inorder(struct TreeNode *node) {
  if (node == NULL)
    return;
  inorder(node->left);
  printf("%d ", node->data);
  inorder(node->right);
}

void display(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return;
  }
  inorder(pq->root);
  printf("\n");
}
