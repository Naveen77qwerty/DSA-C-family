#include <iostream>
#include <vector>
using namespace std;

int N = 8;
vector<vector<int>> board;
vector<int> colUsed;
vector<int> diag1Used;
vector<int> diag2Used;

bool solveNQueens(int row, int n) {
  if (row == n) {
    return true;
  }

  for (int col = 0; col < n; col++) {
    int d1 = row - col + n - 1;
    int d2 = row + col;

    if (!colUsed[col] && !diag1Used[d1] && !diag2Used[d2]) {
      board[row][col] = 1;
      colUsed[col] = diag1Used[d1] = diag2Used[d2] = 1;

      if (solveNQueens(row + 1, n)) {
        return true;
      }

      board[row][col] = 0;
      colUsed[col] = diag1Used[d1] = diag2Used[d2] = 0;
    }
  }

  return false;
}

void printSolution(int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cout << (board[i][j] ? 'Q' : '.') << " ";
    }
    cout << endl;
  }
}

int main() {
  int n = N;
  board.assign(n, vector<int>(n, 0));
  colUsed.assign(n, 0);
  diag1Used.assign(2 * n - 1, 0);
  diag2Used.assign(2 * n - 1, 0);

  if (solveNQueens(0, n)) {
    printSolution(n);
  } else {
    cout << "No solution exists" << endl;
  }

  return 0;
}
