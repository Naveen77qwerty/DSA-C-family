#include <stdio.h>

int isSafe(int board[][8], int row, int col, int n) {
  for (int i = 0; i < row; i++) {
    if (board[i][col]) {
      return 0;
    }
  }

  for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
    if (board[i][j]) {
      return 0;
    }
  }

  for (int i = row, j = col; i >= 0 && j < n; i--, j++) {
    if (board[i][j]) {
      return 0;
    }
  }

  return 1;
}

int solveNQueens(int board[][8], int row, int n) {
  if (row == n) {
    return 1;
  }

  for (int col = 0; col < n; col++) {
    if (isSafe(board, row, col, n)) {
      board[row][col] = 1;

      if (solveNQueens(board, row + 1, n)) {
        return 1;
      }

      board[row][col] = 0;
    }
  }

  return 0;
}

void printSolution(int board[][8], int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("%c ", board[i][j] ? 'Q' : '.');
    }
    printf("\n");
  }
}

int main() {
  int n = 8;
  int board[8][8] = {0};

  if (solveNQueens(board, 0, n)) {
    printSolution(board, n);
  } else {
    printf("No solution exists\n");
  }

  return 0;
}
