// Patricia Tree (compressed trie / radix tree) for lowercase words.
// A normal trie spends one node per character. A Patricia tree merges
// every chain of single-child nodes into one edge carrying a whole
// substring, so the node count is proportional to the number of words
// rather than their total length. Inserting a word that diverges in the
// middle of an edge splits that edge in two.
// Search / insert are O(length of the word).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
  char *label;  // substring on the edge leading into this node
  int isWord;
  struct Node *child[26];  // indexed by the first letter of the child's label
};

struct Node *createNode(const char *label, int len, int isWord) {
  struct Node *n = calloc(1, sizeof(struct Node));
  n->label = malloc(len + 1);
  memcpy(n->label, label, len);
  n->label[len] = '\0';
  n->isWord = isWord;
  return n;
}

void insert(struct Node *root, const char *word) {
  struct Node *node = root;

  while (*word) {
    int c = *word - 'a';
    struct Node *ch = node->child[c];

    if (!ch) {  // no edge starts with this letter: add the rest as one edge
      node->child[c] = createNode(word, strlen(word), 1);
      return;
    }

    // how much of the edge label matches the remaining word
    int i = 0;
    while (ch->label[i] && word[i] == ch->label[i])
      i++;

    if (ch->label[i] == '\0') {  // whole edge matched, keep descending
      word += i;
      node = ch;
      if (!*word) {
        ch->isWord = 1;
        return;
      }
      continue;
    }

    // diverges inside the edge: put a new node at the split point, and
    // hang the old node below it with the unmatched tail of its label
    struct Node *split = createNode(ch->label, i, 0);
    node->child[c] = split;

    char *rest = strdup(ch->label + i);
    free(ch->label);
    ch->label = rest;
    split->child[rest[0] - 'a'] = ch;

    word += i;
    if (!*word)
      split->isWord = 1;  // the word ends exactly at the split
    else
      split->child[*word - 'a'] = createNode(word, strlen(word), 1);
    return;
  }
}

int search(struct Node *root, const char *word) {
  struct Node *node = root;

  while (*word) {
    struct Node *ch = node->child[*word - 'a'];
    if (!ch)
      return 0;

    int len = strlen(ch->label);
    if (strncmp(word, ch->label, len) != 0)
      return 0;  // word leaves the edge partway through, or ends inside it

    word += len;
    node = ch;
  }
  return node->isWord;
}

void display(struct Node *node, int depth) {
  for (int c = 0; c < 26; c++) {
    struct Node *ch = node->child[c];
    if (!ch)
      continue;
    printf("%*s%s%s\n", depth * 2, "", ch->label, ch->isWord ? " *" : "");
    display(ch, depth + 1);
  }
}

int main() {
  struct Node *root = createNode("", 0, 0);
  const char *words[] = {"romane", "romanus", "romulus", "rubens", "ruber", "rubicon", "rubicundus"};
  for (int i = 0; i < 7; i++)
    insert(root, words[i]);

  printf("Tree (* marks the end of a word):\n");
  display(root, 0);

  const char *queries[] = {"romulus", "rubicon", "roman", "rub", "ruby"};
  for (int i = 0; i < 5; i++)
    printf("%-8s -> %s\n", queries[i], search(root, queries[i]) ? "found" : "not found");
  return 0;
}
