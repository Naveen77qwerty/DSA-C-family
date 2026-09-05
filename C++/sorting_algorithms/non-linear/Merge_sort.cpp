#include <iostream>
using namespace std;

void print(int arr[], int size) {
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void merger(int left[], int leftsize, int right[], int rightsize, int arr[]) {
    int i = 0, j = 0, k = 0;
    while (i < leftsize && j < rightsize)
        arr[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    while (i < leftsize)
        arr[k++] = left[i++];
    while (j < rightsize)
        arr[k++] = right[j++];
}

void merge_sort(int arr[], int size) {
    if (size <= 1)
        return;

    int mid = size / 2;
    int left[mid], right[size - mid];

    for (int i = 0; i < mid; i++)
        left[i] = arr[i];
    for (int i = mid; i < size; i++)
        right[i - mid] = arr[i];

    merge_sort(left, mid);
    merge_sort(right, size - mid);
    merger(left, mid, right, size - mid, arr);
}

int main() {
    int arr[] = {12, 87, 54, 21, 58, 45, 32, 90, 11, 67};
    int size = sizeof(arr) / sizeof(arr[0]);

    merge_sort(arr, size);
    print(arr, size);
    return 0;
}
