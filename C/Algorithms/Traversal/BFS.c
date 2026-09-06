#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "../../data_structures/non-linear/Graphs/AdjacencyListGraph.c"

struct QNode {
  int vertex;
  struct QNode *next;
};

struct Queue {
  struct QNode *front, *rear;
};

void initQueue(struct Queue *q) { q->front = q->rear = NULL; }

bool isQueueEmpty(struct Queue *q) { return q->front == NULL; }

void enqueue(struct Queue *q, int vertex) {
  struct QNode *newNode = (struct QNode *)malloc(sizeof(struct QNode));
  newNode->vertex = vertex;
  newNode->next = NULL;
  if (q->rear == NULL) {
    q->front = q->rear = newNode;
    return;
  }
  q->rear->next = newNode;
  q->rear = newNode;
}

int dequeue(struct Queue *q) {
  struct QNode *temp = q->front;
  int vertex = temp->vertex;
  q->front = q->front->next;
  if (q->front == NULL)
    q->rear = NULL;
  free(temp);
  return vertex;
}

void BFS(struct Graph *graph, int start) {
  bool visited[MAX_VERTICES] = {false};
  struct Queue q;
  initQueue(&q);

  visited[start] = true;
  enqueue(&q, start);

  while (!isQueueEmpty(&q)) {
    int curr = dequeue(&q);
    printf("%d ", curr);

    struct AdjNode *temp = graph->adjLists[curr];
    while (temp != NULL) {
      if (!visited[temp->vertex]) {
        visited[temp->vertex] = true;
        enqueue(&q, temp->vertex);
      }
      temp = temp->next;
    }
  }
  printf("\n");
}
