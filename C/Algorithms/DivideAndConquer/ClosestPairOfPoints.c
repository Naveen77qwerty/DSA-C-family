#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

typedef struct {
  float x, y;
} Point;

int compareX(const void *a, const void *b) {
  Point *p1 = (Point *)a;
  Point *p2 = (Point *)b;
  return (p1->x > p2->x) - (p1->x < p2->x);
}

int compareY(const void *a, const void *b) {
  Point *p1 = (Point *)a;
  Point *p2 = (Point *)b;
  return (p1->y > p2->y) - (p1->y < p2->y);
}

float dist(Point p1, Point p2) {
  return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

float bruteForce(Point points[], int n) {
  float min = FLT_MAX;

  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      float d = dist(points[i], points[j]);
      if (d < min) {
        min = d;
      }
    }
  }

  return min;
}

float min(float a, float b) {
  return a < b ? a : b;
}

float stripClosest(Point strip[], int size, float d) {
  float min = d;

  qsort(strip, size, sizeof(Point), compareY);

  for (int i = 0; i < size; i++) {
    for (int j = i + 1; j < size && (strip[j].y - strip[i].y) < min; j++) {
      float distance = dist(strip[i], strip[j]);
      if (distance < min) {
        min = distance;
      }
    }
  }

  return min;
}

float closestUtil(Point points[], int n) {
  if (n <= 3) {
    return bruteForce(points, n);
  }

  int mid = n / 2;
  Point midPoint = points[mid];

  float dl = closestUtil(points, mid);
  float dr = closestUtil(points + mid, n - mid);
  float d = min(dl, dr);

  Point strip[n];
  int j = 0;
  for (int i = 0; i < n; i++) {
    if (fabs(points[i].x - midPoint.x) < d) {
      strip[j++] = points[i];
    }
  }

  return min(d, stripClosest(strip, j, d));
}

float closestPair(Point points[], int n) {
  qsort(points, n, sizeof(Point), compareX);
  return closestUtil(points, n);
}

int main() {
  Point points[] = {{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};
  int n = sizeof(points) / sizeof(points[0]);

  printf("The smallest distance is %.4f\n", closestPair(points, n));

  return 0;
}
