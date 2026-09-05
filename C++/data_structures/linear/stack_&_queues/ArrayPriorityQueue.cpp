#include <iostream>
#include <vector>
using namespace std;

class PriorityQueue
{
private:
    vector<int> arr;

public:
    bool isEmpty() { return arr.empty(); }

    void insert(int value) { arr.push_back(value); }

    int peekMax()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return -1;
        }
        int maxIndex = 0;
        for (size_t i = 1; i < arr.size(); i++)
            if (arr[i] > arr[maxIndex])
                maxIndex = i;
        return arr[maxIndex];
    }

    int extractMax()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return -1;
        }
        int maxIndex = 0;
        for (size_t i = 1; i < arr.size(); i++)
            if (arr[i] > arr[maxIndex])
                maxIndex = i;

        int maxValue = arr[maxIndex];
        arr.erase(arr.begin() + maxIndex);
        return maxValue;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }
        for (int value : arr)
            cout << value << " ";
        cout << endl;
    }
};
