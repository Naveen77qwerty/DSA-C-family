#include <stdio.h>
#include <limits.h>

#define N 4

int finalRes = INT_MAX;
int finalPath[N + 1];
int visited[N];

int firstMin(int cost[N][N], int i) {
  int min = INT_MAX;
  for (int k = 0; k < N; k++) {
    if (cost[i][k] != 0 && cost[i][k] < min) {
      min = cost[i][k];
    }
  }
  return min;
}

int secondMin(int cost[N][N], int i) {
  int first = INT_MAX, second = INT_MAX;
  for (int j = 0; j < N; j++) {
    if (i == j || cost[i][j] == 0) {
      continue;
    }
    if (cost[i][j] <= first) {
      second = first;
      first = cost[i][j];
    } else if (cost[i][j] <= second) {
      second = cost[i][j];
    }
  }
  return second;
}

void copyToFinal(int currPath[N + 1]) {
  for (int i = 0; i < N; i++) {
    finalPath[i] = currPath[i];
  }
  finalPath[N] = currPath[0];
}

void tspRec(int cost[N][N], int currBound, int currWeight, int level, int currPath[N + 1]) {
  if (level == N) {
    if (cost[currPath[level - 1]][currPath[0]] != 0) {
      int currRes = currWeight + cost[currPath[level - 1]][currPath[0]];
      if (currRes < finalRes) {
        copyToFinal(currPath);
        finalRes = currRes;
      }
    }
    return;
  }

  for (int i = 0; i < N; i++) {
    if (cost[currPath[level - 1]][i] != 0 && !visited[i]) {
      int temp = currBound;
      currWeight += cost[currPath[level - 1]][i];

      if (level == 1) {
        currBound -= ((firstMin(cost, currPath[level - 1]) + firstMin(cost, i)) / 2);
      } else {
        currBound -= ((secondMin(cost, currPath[level - 1]) + firstMin(cost, i)) / 2);
      }

      if (currBound + currWeight < finalRes) {
        currPath[level] = i;
        visited[i] = 1;
        tspRec(cost, currBound, currWeight, level + 1, currPath);
      }

      currWeight -= cost[currPath[level - 1]][i];
      currBound = temp;
      visited[i] = 0;
    }
  }
}

void tsp(int cost[N][N]) {
  int currPath[N + 1];
  int currBound = 0;

  for (int i = 0; i < N + 1; i++) {
    currPath[i] = -1;
  }
  for (int i = 0; i < N; i++) {
    visited[i] = 0;
  }

  for (int i = 0; i < N; i++) {
    currBound += (firstMin(cost, i) + secondMin(cost, i));
  }
  currBound = (currBound & 1) ? currBound / 2 + 1 : currBound / 2;

  visited[0] = 1;
  currPath[0] = 0;

  tspRec(cost, currBound, 0, 1, currPath);
}

int main() {
  int cost[N][N] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
  };

  tsp(cost);

  printf("Minimum cost: %d\n", finalRes);
  printf("Path: ");
  for (int i = 0; i <= N; i++) {
    printf("%d ", finalPath[i]);
  }
  printf("\n");

  return 0;
}
