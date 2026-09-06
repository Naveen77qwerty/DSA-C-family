#include <stdio.h>
#include <stdlib.h>

struct Point {
  int x, y;
};

int sideOfLine(struct Point p1, struct Point p2, struct Point p) {
  int val = (p.y - p1.y) * (p2.x - p1.x) - (p2.y - p1.y) * (p.x - p1.x);
  if (val > 0)
    return 1;
  if (val < 0)
    return -1;
  return 0;
}

int distanceFromLine(struct Point p1, struct Point p2, struct Point p) {
  int val = (p.y - p1.y) * (p2.x - p1.x) - (p2.y - p1.y) * (p.x - p1.x);
  return val < 0 ? -val : val;
}

void findHull(struct Point points[], int n, struct Point p1, struct Point p2, int side, struct Point hull[], int *hullSize) {
  int farthestIndex = -1;
  int maxDist = 0;

  for (int i = 0; i < n; i++) {
    if (sideOfLine(p1, p2, points[i]) == side) {
      int dist = distanceFromLine(p1, p2, points[i]);
      if (dist > maxDist) {
        maxDist = dist;
        farthestIndex = i;
      }
    }
  }

  if (farthestIndex == -1) {
    hull[*hullSize] = p2;
    (*hullSize)++;
    return;
  }

  struct Point farthest = points[farthestIndex];
  findHull(points, n, p1, farthest, -sideOfLine(p1, farthest, p2), hull, hullSize);
  findHull(points, n, farthest, p2, -sideOfLine(farthest, p2, p1), hull, hullSize);
}

void quickHull(struct Point points[], int n) {
  if (n < 3) {
    printf("Convex hull requires at least 3 points\n");
    return;
  }

  int minIndex = 0, maxIndex = 0;
  for (int i = 1; i < n; i++) {
    if (points[i].x < points[minIndex].x)
      minIndex = i;
    if (points[i].x > points[maxIndex].x)
      maxIndex = i;
  }

  struct Point minPoint = points[minIndex];
  struct Point maxPoint = points[maxIndex];

  struct Point hull[n];
  int hullSize = 0;

  findHull(points, n, minPoint, maxPoint, 1, hull, &hullSize);
  findHull(points, n, maxPoint, minPoint, 1, hull, &hullSize);

  printf("Convex Hull:\n");
  for (int i = 0; i < hullSize; i++)
    printf("(%d, %d)\n", hull[i].x, hull[i].y);
}

int main() {
  struct Point points[] = {{0, 3}, {1, 1}, {2, 2}, {4, 4}, {0, 0}, {1, 2}, {3, 1}, {3, 3}};
  int n = sizeof(points) / sizeof(points[0]);

  quickHull(points, n);
  return 0;
}
