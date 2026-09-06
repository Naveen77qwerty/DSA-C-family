#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Item {
    int weight, value;
};

double fractionalKnapsack(vector<Item> &items, int capacity) {
    sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
        return (double)a.value / a.weight > (double)b.value / b.weight;
    });

    double totalValue = 0;
    int remaining = capacity;

    for (size_t i = 0; i < items.size() && remaining > 0; i++) {
        if (items[i].weight <= remaining) {
            totalValue += items[i].value;
            remaining -= items[i].weight;
        } else {
            totalValue += items[i].value * ((double)remaining / items[i].weight);
            remaining = 0;
        }
    }

    return totalValue;
}

int main() {
    vector<Item> items = {{10, 60}, {20, 100}, {30, 120}};
    int capacity = 50;

    cout << "Maximum value: " << fractionalKnapsack(items, capacity) << endl;
    return 0;
}
