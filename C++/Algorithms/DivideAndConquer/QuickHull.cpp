#include <iostream>
#include <vector>
using namespace std;

struct Point {
    int x, y;
};

int sideOfLine(Point p1, Point p2, Point p) {
    int val = (p.y - p1.y) * (p2.x - p1.x) - (p2.y - p1.y) * (p.x - p1.x);
    if (val > 0)
        return 1;
    if (val < 0)
        return -1;
    return 0;
}

int distanceFromLine(Point p1, Point p2, Point p) {
    int val = (p.y - p1.y) * (p2.x - p1.x) - (p2.y - p1.y) * (p.x - p1.x);
    return val < 0 ? -val : val;
}

void findHull(vector<Point> &points, Point p1, Point p2, int side, vector<Point> &hull) {
    int farthestIndex = -1;
    int maxDist = 0;

    for (size_t i = 0; i < points.size(); i++) {
        if (sideOfLine(p1, p2, points[i]) == side) {
            int dist = distanceFromLine(p1, p2, points[i]);
            if (dist > maxDist) {
                maxDist = dist;
                farthestIndex = i;
            }
        }
    }

    if (farthestIndex == -1) {
        hull.push_back(p2);
        return;
    }

    Point farthest = points[farthestIndex];
    findHull(points, p1, farthest, -sideOfLine(p1, farthest, p2), hull);
    findHull(points, farthest, p2, -sideOfLine(farthest, p2, p1), hull);
}

void quickHull(vector<Point> &points) {
    if (points.size() < 3) {
        cout << "Convex hull requires at least 3 points" << endl;
        return;
    }

    size_t minIndex = 0, maxIndex = 0;
    for (size_t i = 1; i < points.size(); i++) {
        if (points[i].x < points[minIndex].x)
            minIndex = i;
        if (points[i].x > points[maxIndex].x)
            maxIndex = i;
    }

    Point minPoint = points[minIndex];
    Point maxPoint = points[maxIndex];

    vector<Point> hull;

    findHull(points, minPoint, maxPoint, 1, hull);
    findHull(points, maxPoint, minPoint, 1, hull);

    cout << "Convex Hull:" << endl;
    for (Point &p : hull)
        cout << "(" << p.x << ", " << p.y << ")" << endl;
}

int main() {
    vector<Point> points = {{0, 3}, {1, 1}, {2, 2}, {4, 4}, {0, 0}, {1, 2}, {3, 1}, {3, 3}};

    quickHull(points);
    return 0;
}
