#include <stdio.h>

#define N 8

int board[N][N];
int colUsed[N];
int diag1Used[2 * N - 1];
int diag2Used[2 * N - 1];

int solveNQueens(int row, int n) {
  if (row == n) {
    return 1;
  }

  for (int col = 0; col < n; col++) {
    int d1 = row - col + n - 1;
    int d2 = row + col;

    if (!colUsed[col] && !diag1Used[d1] && !diag2Used[d2]) {
      board[row][col] = 1;
      colUsed[col] = diag1Used[d1] = diag2Used[d2] = 1;

      if (solveNQueens(row + 1, n)) {
        return 1;
      }

      board[row][col] = 0;
      colUsed[col] = diag1Used[d1] = diag2Used[d2] = 0;
    }
  }

  return 0;
}

void printSolution(int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("%c ", board[i][j] ? 'Q' : '.');
    }
    printf("\n");
  }
}

int main() {
  int n = N;

  if (solveNQueens(0, n)) {
    printSolution(n);
  } else {
    printf("No solution exists\n");
  }

  return 0;
}
