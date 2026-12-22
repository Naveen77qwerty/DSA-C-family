// Skip List.
// A sorted linked list with extra "express lane" pointers. Level 0 links
// every node; each higher level links a random ~half of the nodes below it.
// Search starts on the top lane, moves right while the next key is still
// smaller than the target, then drops down a level - like binary search on
// a list. Randomised levels give expected O(log n) search/insert/delete
// without any of the rebalancing a tree needs.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEVEL 6

struct Node {
  int key;
  struct Node *next[MAX_LEVEL];  // next[i] = following node on level i
};

struct SkipList {
  struct Node *head;  // sentinel, holds no real key
  int level;          // highest level currently in use (0-based)
};

struct Node *createNode(int key) {
  struct Node *n = calloc(1, sizeof(struct Node));
  n->key = key;
  return n;
}

struct SkipList *createSkipList() {
  struct SkipList *sl = malloc(sizeof(struct SkipList));
  sl->head = createNode(0);
  sl->level = 0;
  return sl;
}

// flip a coin until tails: P(level >= k) = 0.5^k
int randomLevel() {
  int lvl = 0;
  while (rand() % 2 == 0 && lvl < MAX_LEVEL - 1)
    lvl++;
  return lvl;
}

int search(struct SkipList *sl, int key) {
  struct Node *cur = sl->head;
  for (int i = sl->level; i >= 0; i--)
    while (cur->next[i] && cur->next[i]->key < key)
      cur = cur->next[i];
  cur = cur->next[0];
  return cur && cur->key == key;
}

void insert(struct SkipList *sl, int key) {
  // update[i] = last node before the insertion point on level i
  struct Node *update[MAX_LEVEL];
  struct Node *cur = sl->head;
  for (int i = sl->level; i >= 0; i--) {
    while (cur->next[i] && cur->next[i]->key < key)
      cur = cur->next[i];
    update[i] = cur;
  }

  cur = cur->next[0];
  if (cur && cur->key == key)
    return;  // no duplicates

  int lvl = randomLevel();
  if (lvl > sl->level) {
    for (int i = sl->level + 1; i <= lvl; i++)
      update[i] = sl->head;
    sl->level = lvl;
  }

  struct Node *node = createNode(key);
  for (int i = 0; i <= lvl; i++) {
    node->next[i] = update[i]->next[i];
    update[i]->next[i] = node;
  }
}

int delete(struct SkipList *sl, int key) {
  struct Node *update[MAX_LEVEL];
  struct Node *cur = sl->head;
  for (int i = sl->level; i >= 0; i--) {
    while (cur->next[i] && cur->next[i]->key < key)
      cur = cur->next[i];
    update[i] = cur;
  }

  cur = cur->next[0];
  if (!cur || cur->key != key)
    return 0;

  for (int i = 0; i <= sl->level; i++) {
    if (update[i]->next[i] != cur)
      break;
    update[i]->next[i] = cur->next[i];
  }
  free(cur);

  // drop empty top lanes
  while (sl->level > 0 && !sl->head->next[sl->level])
    sl->level--;
  return 1;
}

void display(struct SkipList *sl) {
  for (int i = sl->level; i >= 0; i--) {
    printf("Level %d:", i);
    for (struct Node *n = sl->head->next[i]; n; n = n->next[i])
      printf(" %d", n->key);
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  struct SkipList *sl = createSkipList();

  int keys[] = {3, 6, 7, 9, 12, 19, 17, 26, 21, 25};
  for (int i = 0; i < 10; i++)
    insert(sl, keys[i]);

  display(sl);
  printf("Search 19: %s\n", search(sl, 19) ? "found" : "not found");
  printf("Search 15: %s\n", search(sl, 15) ? "found" : "not found");

  delete (sl, 19);
  printf("After deleting 19:\n");
  display(sl);
  printf("Search 19: %s\n", search(sl, 19) ? "found" : "not found");
  return 0;
}
