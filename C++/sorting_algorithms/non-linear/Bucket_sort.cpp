#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void print(vector<float>& arr) {
    for (float x : arr)
        cout << x << " ";
    cout << endl;
}

void bucket_sort(vector<float>& arr) {
    int size = arr.size();
    vector<vector<float>> buckets(size);

    for (int i = 0; i < size; i++) {
        int index = (int)(arr[i] * size);
        if (index >= size)
            index = size - 1;
        buckets[index].push_back(arr[i]);
    }

    int k = 0;
    for (int i = 0; i < size; i++) {
        sort(buckets[i].begin(), buckets[i].end());
        for (float x : buckets[i])
            arr[k++] = x;
    }
}

int main() {
    vector<float> arr = {0.897, 0.565, 0.656, 0.1234, 0.665, 0.3434};

    bucket_sort(arr);
    print(arr);
    return 0;
}
