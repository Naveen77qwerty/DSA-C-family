#include <stdio.h>
#include <stdlib.h>

struct Activity {
  int start, finish;
};

int compareActivities(const void *a, const void *b) {
  return ((struct Activity *)a)->finish - ((struct Activity *)b)->finish;
}

void activitySelection(struct Activity activities[], int n) {
  qsort(activities, n, sizeof(struct Activity), compareActivities);

  printf("Selected activities:\n");
  printf("(%d, %d)\n", activities[0].start, activities[0].finish);
  int lastFinish = activities[0].finish;

  for (int i = 1; i < n; i++) {
    if (activities[i].start >= lastFinish) {
      printf("(%d, %d)\n", activities[i].start, activities[i].finish);
      lastFinish = activities[i].finish;
    }
  }
}

int main() {
  struct Activity activities[] = {{1, 2}, {3, 4}, {0, 6}, {5, 7}, {8, 9}, {5, 9}};
  int n = sizeof(activities) / sizeof(activities[0]);

  activitySelection(activities, n);
  return 0;
}
