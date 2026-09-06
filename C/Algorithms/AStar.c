#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

int heuristic(int x, int y, int destX, int destY) {
  return abs(x - destX) + abs(y - destY);
}

bool isValid(int x, int y, int grid[ROWS][COLS]) {
  return x >= 0 && x < ROWS && y >= 0 && y < COLS && grid[x][y] == 0;
}

void printPath(int parentX[ROWS][COLS], int parentY[ROWS][COLS], int x, int y, int srcX, int srcY) {
  if (x == srcX && y == srcY) {
    printf("(%d, %d) ", x, y);
    return;
  }
  printPath(parentX, parentY, parentX[x][y], parentY[x][y], srcX, srcY);
  printf("(%d, %d) ", x, y);
}

void aStar(int grid[ROWS][COLS], int srcX, int srcY, int destX, int destY) {
  bool closed[ROWS][COLS] = {false};
  int gScore[ROWS][COLS];
  int parentX[ROWS][COLS], parentY[ROWS][COLS];

  for (int i = 0; i < ROWS; i++)
    for (int j = 0; j < COLS; j++)
      gScore[i][j] = INT_MAX;

  gScore[srcX][srcY] = 0;
  parentX[srcX][srcY] = srcX;
  parentY[srcX][srcY] = srcY;

  int dx[] = {-1, 1, 0, 0};
  int dy[] = {0, 0, -1, 1};

  while (true) {
    int bestF = INT_MAX, x = -1, y = -1;
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (!closed[i][j] && gScore[i][j] != INT_MAX) {
          int f = gScore[i][j] + heuristic(i, j, destX, destY);
          if (f < bestF) {
            bestF = f;
            x = i;
            y = j;
          }
        }
      }
    }

    if (x == -1) {
      printf("No path found\n");
      return;
    }

    if (x == destX && y == destY) {
      printPath(parentX, parentY, x, y, srcX, srcY);
      printf("\nTotal cost: %d\n", gScore[x][y]);
      return;
    }

    closed[x][y] = true;

    for (int d = 0; d < 4; d++) {
      int nx = x + dx[d], ny = y + dy[d];
      if (isValid(nx, ny, grid) && !closed[nx][ny]) {
        int tentativeG = gScore[x][y] + 1;
        if (tentativeG < gScore[nx][ny]) {
          gScore[nx][ny] = tentativeG;
          parentX[nx][ny] = x;
          parentY[nx][ny] = y;
        }
      }
    }
  }
}

int main() {
  int grid[ROWS][COLS] = {
      {0, 0, 0, 0, 1},
      {1, 1, 0, 1, 0},
      {0, 0, 0, 0, 0},
      {0, 1, 1, 1, 0},
      {0, 0, 0, 0, 0}
  };

  aStar(grid, 0, 0, 4, 4);
  return 0;
}
