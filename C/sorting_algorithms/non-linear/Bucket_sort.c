#include <stdio.h>

void print(float arr[], int size) {
  for (int i = 0; i < size; i++) {
    printf("%.4f ", arr[i]);
  }
  printf("\n");
}

void insertion_sort(float arr[], int size) {
  for (int i = 1; i < size; i++) {
    float key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }
    arr[j + 1] = key;
  }
}

void bucket_sort(float arr[], int size) {
  float buckets[size][size];
  int bucket_count[size];

  for (int i = 0; i < size; i++)
    bucket_count[i] = 0;

  for (int i = 0; i < size; i++) {
    int index = (int)(arr[i] * size);
    if (index >= size)
      index = size - 1;
    buckets[index][bucket_count[index]++] = arr[i];
  }

  int k = 0;
  for (int i = 0; i < size; i++) {
    insertion_sort(buckets[i], bucket_count[i]);
    for (int j = 0; j < bucket_count[i]; j++)
      arr[k++] = buckets[i][j];
  }
}

int main() {
  float arr[] = {0.897, 0.565, 0.656, 0.1234, 0.665, 0.3434};
  int size = sizeof(arr) / sizeof(arr[0]);

  bucket_sort(arr, size);
  print(arr, size);
  return 0;
}
