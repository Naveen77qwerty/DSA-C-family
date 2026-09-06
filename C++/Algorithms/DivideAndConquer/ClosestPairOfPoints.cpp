#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>
#include <cfloat>
using namespace std;

struct Point {
  float x, y;
};

bool compareX(const Point &p1, const Point &p2) {
  return p1.x < p2.x;
}

bool compareY(const Point &p1, const Point &p2) {
  return p1.y < p2.y;
}

float dist(Point p1, Point p2) {
  return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

float bruteForce(vector<Point> &points, int n) {
  float minDist = FLT_MAX;

  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      minDist = min(minDist, dist(points[i], points[j]));
    }
  }

  return minDist;
}

float stripClosest(vector<Point> &strip, float d) {
  float minDist = d;

  sort(strip.begin(), strip.end(), compareY);

  for (size_t i = 0; i < strip.size(); i++) {
    for (size_t j = i + 1; j < strip.size() && (strip[j].y - strip[i].y) < minDist; j++) {
      minDist = min(minDist, dist(strip[i], strip[j]));
    }
  }

  return minDist;
}

float closestUtil(vector<Point> &points, int left, int n) {
  if (n <= 3) {
    vector<Point> sub(points.begin() + left, points.begin() + left + n);
    return bruteForce(sub, n);
  }

  int mid = n / 2;
  Point midPoint = points[left + mid];

  float dl = closestUtil(points, left, mid);
  float dr = closestUtil(points, left + mid, n - mid);
  float d = min(dl, dr);

  vector<Point> strip;
  for (int i = left; i < left + n; i++) {
    if (fabs(points[i].x - midPoint.x) < d) {
      strip.push_back(points[i]);
    }
  }

  return min(d, stripClosest(strip, d));
}

float closestPair(vector<Point> points) {
  sort(points.begin(), points.end(), compareX);
  return closestUtil(points, 0, points.size());
}

int main() {
  vector<Point> points = {{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};

  cout << "The smallest distance is " << closestPair(points) << endl;

  return 0;
}
