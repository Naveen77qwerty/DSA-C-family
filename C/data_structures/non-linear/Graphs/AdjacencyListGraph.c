#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

struct AdjNode {
  int vertex;
  struct AdjNode *next;
};

struct Graph {
  int numVertices;
  struct AdjNode *adjLists[MAX_VERTICES];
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

struct AdjNode *createAdjNode(int vertex) {
  struct AdjNode *node = (struct AdjNode *)malloc(sizeof(struct AdjNode));
  node->vertex = vertex;
  node->next = NULL;
  return node;
}

struct Graph *createGraph(int numVertices) {
  struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
  graph->numVertices = numVertices;
  for (int i = 0; i < numVertices; i++) {
    graph->adjLists[i] = NULL;
    graph->visited[i] = false;
  }
  return graph;
}

void addEdge(struct Graph *graph, int src, int dest) {
  struct AdjNode *node = createAdjNode(dest);
  node->next = graph->adjLists[src];
  graph->adjLists[src] = node;

  node = createAdjNode(src);
  node->next = graph->adjLists[dest];
  graph->adjLists[dest] = node;
}

void display(struct Graph *graph) {
  for (int i = 0; i < graph->numVertices; i++) {
    printf("%d: ", i);
    struct AdjNode *temp = graph->adjLists[i];
    while (temp != NULL) {
      printf("%d ", temp->vertex);
      temp = temp->next;
    }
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

    struct AdjNode *temp = graph->adjLists[curr];
    while (temp != NULL) {
      if (!graph->visited[temp->vertex]) {
        graph->visited[temp->vertex] = true;
        enqueue(&q, temp->vertex);
      }
      temp = temp->next;
    }
  }
  printf("\n");
}

void DFSUtil(struct Graph *graph, int vertex) {
  graph->visited[vertex] = true;
  printf("%d ", vertex);

  struct AdjNode *temp = graph->adjLists[vertex];
  while (temp != NULL) {
    if (!graph->visited[temp->vertex])
      DFSUtil(graph, temp->vertex);
    temp = temp->next;
  }
}

void DFS(struct Graph *graph, int start) {
  resetVisited(graph);
  DFSUtil(graph, start);
  printf("\n");
}
