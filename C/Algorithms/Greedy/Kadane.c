#include <stdio.h>

int kadane(int arr[], int n) {
  int maxSum = arr[0];
  int currSum = arr[0];

  for (int i = 1; i < n; i++) {
    currSum = currSum + arr[i] > arr[i] ? currSum + arr[i] : arr[i];
    maxSum = currSum > maxSum ? currSum : maxSum;
  }

  return maxSum;
}

int main() {
  int arr[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
  int n = sizeof(arr) / sizeof(arr[0]);

  printf("Maximum subarray sum: %d\n", kadane(arr, n));
  return 0;
}
