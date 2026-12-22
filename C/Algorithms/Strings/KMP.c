// Knuth-Morris-Pratt string matching.
// Naive matching restarts from scratch after a mismatch. KMP instead
// precomputes, for every prefix of the pattern, the length of its longest
// proper prefix that is also a suffix (the LPS table). On a mismatch that
// table says how far the pattern can slide without re-reading text we have
// already matched, so the text pointer never moves backwards.
// O(n + m) time, O(m) extra space.
#include <stdio.h>
#include <string.h>

void buildLPS(const char *pattern, int m, int lps[]) {
  int len = 0;  // length of the current matching prefix-suffix
  lps[0] = 0;

  for (int i = 1; i < m;) {
    if (pattern[i] == pattern[len]) {
      lps[i++] = ++len;
    } else if (len > 0) {
      // fall back to the next shorter prefix-suffix; don't advance i
      len = lps[len - 1];
    } else {
      lps[i++] = 0;
    }
  }
}

// prints every index where pattern occurs in text; returns the count
int kmpSearch(const char *text, const char *pattern) {
  int n = strlen(text), m = strlen(pattern);
  if (m == 0 || m > n)
    return 0;

  int lps[m];
  buildLPS(pattern, m, lps);

  int count = 0;
  for (int i = 0, j = 0; i < n;) {
    if (text[i] == pattern[j]) {
      i++;
      j++;
      if (j == m) {
        printf("Pattern found at index %d\n", i - j);
        count++;
        j = lps[j - 1];  // keep going, overlapping matches are allowed
      }
    } else if (j > 0) {
      j = lps[j - 1];
    } else {
      i++;
    }
  }
  return count;
}

int main() {
  const char *text = "ABABDABACDABABCABABABAB";
  const char *pattern = "ABABCABAB";

  if (kmpSearch(text, pattern) == 0)
    printf("Pattern not found\n");
  return 0;
}
