#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Activity {
    int start, finish;
};

void activitySelection(vector<Activity> &activities) {
    sort(activities.begin(), activities.end(),
         [](const Activity &a, const Activity &b) { return a.finish < b.finish; });

    cout << "Selected activities:" << endl;
    cout << "(" << activities[0].start << ", " << activities[0].finish << ")" << endl;
    int lastFinish = activities[0].finish;

    for (size_t i = 1; i < activities.size(); i++) {
        if (activities[i].start >= lastFinish) {
            cout << "(" << activities[i].start << ", " << activities[i].finish << ")" << endl;
            lastFinish = activities[i].finish;
        }
    }
}

int main() {
    vector<Activity> activities = {{1, 2}, {3, 4}, {0, 6}, {5, 7}, {8, 9}, {5, 9}};

    activitySelection(activities);
    return 0;
}
