#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define MAX_EDGES 1000

struct Edge {
  int src, dest;
};

struct Graph {
  int numVertices;
  int numEdges;
  struct Edge edges[MAX_EDGES];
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
  graph->numEdges = 0;
  return graph;
}

void addEdge(struct Graph *graph, int src, int dest) {
  graph->edges[graph->numEdges].src = src;
  graph->edges[graph->numEdges].dest = dest;
  graph->numEdges++;
}

void display(struct Graph *graph) {
  for (int i = 0; i < graph->numEdges; i++)
    printf("%d - %d\n", graph->edges[i].src, graph->edges[i].dest);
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

    for (int i = 0; i < graph->numEdges; i++) {
      int neighbor = -1;
      if (graph->edges[i].src == curr)
        neighbor = graph->edges[i].dest;
      else if (graph->edges[i].dest == curr)
        neighbor = graph->edges[i].src;

      if (neighbor != -1 && !visited[neighbor]) {
        visited[neighbor] = true;
        enqueue(&q, neighbor);
      }
    }
  }
  printf("\n");
}

void DFSUtil(struct Graph *graph, int vertex, bool *visited) {
  visited[vertex] = true;
  printf("%d ", vertex);

  for (int i = 0; i < graph->numEdges; i++) {
    int neighbor = -1;
    if (graph->edges[i].src == vertex)
      neighbor = graph->edges[i].dest;
    else if (graph->edges[i].dest == vertex)
      neighbor = graph->edges[i].src;

    if (neighbor != -1 && !visited[neighbor])
      DFSUtil(graph, neighbor, visited);
  }
}

void DFS(struct Graph *graph, int start) {
  bool visited[MAX_VERTICES] = {false};
  DFSUtil(graph, start, visited);
  printf("\n");
}
