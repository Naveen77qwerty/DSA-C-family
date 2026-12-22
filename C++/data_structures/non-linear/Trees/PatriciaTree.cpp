// Patricia Tree (compressed trie / radix tree) for lowercase words.
// A normal trie spends one node per character. A Patricia tree merges
// every chain of single-child nodes into one edge carrying a whole
// substring, so the node count is proportional to the number of words
// rather than their total length. Inserting a word that diverges in the
// middle of an edge splits that edge in two.
// Search / insert are O(length of the word).
#include <iostream>
#include <map>
#include <string>
using namespace std;

struct Node {
    string label;  // substring on the edge leading into this node
    bool isWord;
    map<char, Node *> child;  // keyed by the first letter of the child's label
    Node(string label, bool isWord) : label(label), isWord(isWord) {}
};

class PatriciaTree {
    Node *root = new Node("", false);

    void display(Node *node, int depth) const {
        for (auto &[c, ch] : node->child) {
            cout << string(depth * 2, ' ') << ch->label << (ch->isWord ? " *" : "") << "\n";
            display(ch, depth + 1);
        }
    }

    void destroy(Node *node) {
        for (auto &[c, ch] : node->child)
            destroy(ch);
        delete node;
    }

public:
    ~PatriciaTree() { destroy(root); }

    void insert(string word) {
        Node *node = root;

        while (!word.empty()) {
            auto it = node->child.find(word[0]);

            if (it == node->child.end()) {  // no edge starts with this letter: add the rest as one edge
                node->child[word[0]] = new Node(word, true);
                return;
            }

            Node *ch = it->second;

            // how much of the edge label matches the remaining word
            size_t i = 0;
            while (i < ch->label.size() && i < word.size() && word[i] == ch->label[i])
                i++;

            if (i == ch->label.size()) {  // whole edge matched, keep descending
                word = word.substr(i);
                node = ch;
                if (word.empty()) {
                    ch->isWord = true;
                    return;
                }
                continue;
            }

            // diverges inside the edge: put a new node at the split point, and
            // hang the old node below it with the unmatched tail of its label
            Node *split = new Node(ch->label.substr(0, i), false);
            node->child[word[0]] = split;

            ch->label = ch->label.substr(i);
            split->child[ch->label[0]] = ch;

            word = word.substr(i);
            if (word.empty())
                split->isWord = true;  // the word ends exactly at the split
            else
                split->child[word[0]] = new Node(word, true);
            return;
        }
    }

    bool search(const string &word) const {
        Node *node = root;
        size_t pos = 0;

        while (pos < word.size()) {
            auto it = node->child.find(word[pos]);
            if (it == node->child.end())
                return false;

            Node *ch = it->second;
            if (word.compare(pos, ch->label.size(), ch->label) != 0)
                return false;  // word leaves the edge partway through, or ends inside it

            pos += ch->label.size();
            node = ch;
        }
        return node->isWord;
    }

    void display() const { display(root, 0); }
};

int main() {
    PatriciaTree tree;
    for (string w : {"romane", "romanus", "romulus", "rubens", "ruber", "rubicon", "rubicundus"})
        tree.insert(w);

    cout << "Tree (* marks the end of a word):\n";
    tree.display();

    for (string q : {"romulus", "rubicon", "roman", "rub", "ruby"})
        cout << q << " -> " << (tree.search(q) ? "found" : "not found") << "\n";
    return 0;
}
