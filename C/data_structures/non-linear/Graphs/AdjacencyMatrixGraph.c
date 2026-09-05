#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

struct Graph {
  int numVertices;
  int matrix[MAX_VERTICES][MAX_VERTICES];
  bool visited[MAX_VERTICES];
};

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

struct Graph *createGraph(int numVertices) {
  struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
  graph->numVertices = numVertices;
  for (int i = 0; i < numVertices; i++) {
    graph->visited[i] = false;
    for (int j = 0; j < numVertices; j++)
      graph->matrix[i][j] = 0;
  }
  return graph;
}

void addEdge(struct Graph *graph, int src, int dest) {
  graph->matrix[src][dest] = 1;
  graph->matrix[dest][src] = 1;
}

void display(struct Graph *graph) {
  for (int i = 0; i < graph->numVertices; i++) {
    for (int j = 0; j < graph->numVertices; j++)
      printf("%d ", graph->matrix[i][j]);
    printf("\n");
  }
}

void resetVisited(struct Graph *graph) {
  for (int i = 0; i < graph->numVertices; i++)
    graph->visited[i] = false;
}

void BFS(struct Graph *graph, int start) {
  resetVisited(graph);
  struct Queue q;
  initQueue(&q);

  graph->visited[start] = true;
  enqueue(&q, start);

  while (!isQueueEmpty(&q)) {
    int curr = dequeue(&q);
    printf("%d ", curr);

    for (int i = 0; i < graph->numVertices; i++) {
      if (graph->matrix[curr][i] && !graph->visited[i]) {
        graph->visited[i] = true;
        enqueue(&q, i);
      }
    }
  }
  printf("\n");
}

void DFSUtil(struct Graph *graph, int vertex) {
  graph->visited[vertex] = true;
  printf("%d ", vertex);

  for (int i = 0; i < graph->numVertices; i++)
    if (graph->matrix[vertex][i] && !graph->visited[i])
      DFSUtil(graph, i);
}

void DFS(struct Graph *graph, int start) {
  resetVisited(graph);
  DFSUtil(graph, start);
  printf("\n");
}
