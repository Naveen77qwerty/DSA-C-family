#include <iostream>
#include <vector>
using namespace std;

int N = 4;

bool wPrefersM1OverM(vector<vector<int>> &prefer, int w, int m, int m1) {
  for (int i = 0; i < N; i++) {
    if (prefer[N + w][i] == m1) {
      return true;
    }
    if (prefer[N + w][i] == m) {
      return false;
    }
  }
  return false;
}

void stableMarriage(vector<vector<int>> &prefer) {
  vector<int> wPartner(N, -1);
  vector<bool> mFree(N, false);

  int freeCount = N;

  while (freeCount > 0) {
    int m;
    for (m = 0; m < N; m++) {
      if (mFree[m] == false) {
        break;
      }
    }

    for (int i = 0; i < N && mFree[m] == false; i++) {
      int w = prefer[m][i];

      if (wPartner[w] == -1) {
        wPartner[w] = m;
        mFree[m] = true;
        freeCount--;
      } else {
        int m1 = wPartner[w];

        if (wPrefersM1OverM(prefer, w, m, m1) == false) {
          wPartner[w] = m;
          mFree[m] = true;
          mFree[m1] = false;
        }
      }
    }
  }

  cout << "Woman  Man" << endl;
  for (int i = 0; i < N; i++) {
    cout << " " << i << "\t" << wPartner[i] << endl;
  }
}

int main() {
  vector<vector<int>> prefer = {
    {0, 1, 2, 3},
    {0, 2, 3, 1},
    {1, 0, 3, 2},
    {0, 3, 1, 2},
    {0, 1, 2, 3},
    {0, 2, 3, 1},
    {1, 0, 3, 2},
    {0, 3, 1, 2}
  };

  stableMarriage(prefer);

  return 0;
}
