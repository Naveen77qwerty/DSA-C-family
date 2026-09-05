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

bool insert(struct PriorityQueue *pq, int value) {
  if (isFull(pq)) {
    printf("Queue is full\n");
    return false;
  }
  pq->arr[pq->size++] = value;
  return true;
}

int peekMax(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return -1;
  }
  int maxIndex = 0;
  for (int i = 1; i < pq->size; i++)
    if (pq->arr[i] > pq->arr[maxIndex])
      maxIndex = i;
  return pq->arr[maxIndex];
}

int extractMax(struct PriorityQueue *pq) {
  if (isEmpty(pq)) {
    printf("Queue is empty\n");
    return -1;
  }
  int maxIndex = 0;
  for (int i = 1; i < pq->size; i++)
    if (pq->arr[i] > pq->arr[maxIndex])
      maxIndex = i;

  int maxValue = pq->arr[maxIndex];
  for (int i = maxIndex; i < pq->size - 1; i++)
    pq->arr[i] = pq->arr[i + 1];
  pq->size--;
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
