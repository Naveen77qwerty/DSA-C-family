#include <stdbool.h>
#include <stdio.h>

#define MAX 100

struct PriorityQueue {
  int arr[MAX];
  int size;
};

void initQueue(struct PriorityQueue *pq) { pq->size = 0; }

bool isEmpty(struct PriorityQueue *pq) { return pq->size == 0; }

bool isFull(struct PriorityQueue *pq) { return pq->size == MAX; }

void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

void heapifyUp(struct PriorityQueue *pq, int index) {
  while (index > 0) {
    int parent = (index - 1) / 2;
    if (pq->arr[index] <= pq->arr[parent])
      break;
    swap(&pq->arr[index], &pq->arr[parent]);
    index = parent;
  }
}

void heapifyDown(struct PriorityQueue *pq, int index) {
  while (true) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int largest = index;

    if (left < pq->size && pq->arr[left] > pq->arr[largest])
      largest = left;
    if (right < pq->size && pq->arr[right] > pq->arr[largest])
      largest = right;

    if (largest == index)
      break;

    swap(&pq->arr[index], &pq->arr[largest]);
    index = largest;
  }
}

bool insert(struct PriorityQueue *pq, int value) {
  if (isFull(pq)) {
    printf("Queue is full\n");
    return false;
  }
  pq->arr[pq->size] = value;
  heapifyUp(pq, pq->size);
  pq->size++;
  return true;
}

int peekMax(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return -1;
  }
  return pq->arr[0];
}

int extractMax(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return -1;
  }
  int maxValue = pq->arr[0];
  pq->arr[0] = pq->arr[pq->size - 1];
  pq->size--;
  heapifyDown(pq, 0);
  return maxValue;
}

void display(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return;
  }
  for (int i = 0; i < pq->size; i++)
    printf("%d ", pq->arr[i]);
  printf("\n");
}
