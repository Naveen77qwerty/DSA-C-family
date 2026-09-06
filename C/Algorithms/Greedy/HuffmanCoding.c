#include <stdio.h>
#include <stdlib.h>

#define MAX_CHARS 256

struct Node {
  char ch;
  int freq;
  struct Node *left, *right;
};

struct MinHeap {
  int size;
  struct Node *nodes[MAX_CHARS];
};

struct Node *createNode(char ch, int freq, struct Node *left, struct Node *right) {
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));
  node->ch = ch;
  node->freq = freq;
  node->left = left;
  node->right = right;
  return node;
}

void swapNodes(struct Node **a, struct Node **b) {
  struct Node *temp = *a;
  *a = *b;
  *b = temp;
}

void heapifyDown(struct MinHeap *heap, int idx) {
  int smallest = idx;
  int left = 2 * idx + 1;
  int right = 2 * idx + 2;

  if (left < heap->size && heap->nodes[left]->freq < heap->nodes[smallest]->freq)
    smallest = left;
  if (right < heap->size && heap->nodes[right]->freq < heap->nodes[smallest]->freq)
    smallest = right;

  if (smallest != idx) {
    swapNodes(&heap->nodes[idx], &heap->nodes[smallest]);
    heapifyDown(heap, smallest);
  }
}

void heapifyUp(struct MinHeap *heap, int idx) {
  while (idx > 0 && heap->nodes[(idx - 1) / 2]->freq > heap->nodes[idx]->freq) {
    swapNodes(&heap->nodes[idx], &heap->nodes[(idx - 1) / 2]);
    idx = (idx - 1) / 2;
  }
}

void insertHeap(struct MinHeap *heap, struct Node *node) {
  heap->nodes[heap->size] = node;
  heap->size++;
  heapifyUp(heap, heap->size - 1);
}

struct Node *extractMin(struct MinHeap *heap) {
  struct Node *min = heap->nodes[0];
  heap->nodes[0] = heap->nodes[heap->size - 1];
  heap->size--;
  heapifyDown(heap, 0);
  return min;
}

void printCodes(struct Node *root, int code[], int depth) {
  if (root->left == NULL && root->right == NULL) {
    printf("%c: ", root->ch);
    for (int i = 0; i < depth; i++)
      printf("%d", code[i]);
    printf("\n");
    return;
  }

  code[depth] = 0;
  printCodes(root->left, code, depth + 1);
  code[depth] = 1;
  printCodes(root->right, code, depth + 1);
}

void huffmanCoding(char chars[], int freq[], int n) {
  struct MinHeap heap;
  heap.size = 0;

  for (int i = 0; i < n; i++)
    insertHeap(&heap, createNode(chars[i], freq[i], NULL, NULL));

  while (heap.size > 1) {
    struct Node *left = extractMin(&heap);
    struct Node *right = extractMin(&heap);
    struct Node *merged = createNode('$', left->freq + right->freq, left, right);
    insertHeap(&heap, merged);
  }

  struct Node *root = extractMin(&heap);
  int code[MAX_CHARS];
  printCodes(root, code, 0);
}

int main() {
  char chars[] = {'a', 'b', 'c', 'd', 'e', 'f'};
  int freq[] = {5, 9, 12, 13, 16, 45};
  int n = sizeof(chars) / sizeof(chars[0]);

  huffmanCoding(chars, freq, n);
  return 0;
}
