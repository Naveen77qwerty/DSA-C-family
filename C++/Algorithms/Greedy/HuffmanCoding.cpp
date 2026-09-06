#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f, Node *l, Node *r) : ch(c), freq(f), left(l), right(r) {}
};

struct CompareNodes {
    bool operator()(Node *a, Node *b) { return a->freq > b->freq; }
};

void printCodes(Node *root, vector<int> &code) {
    if (!root->left && !root->right) {
        cout << root->ch << ": ";
        for (int bit : code)
            cout << bit;
        cout << endl;
        return;
    }

    code.push_back(0);
    printCodes(root->left, code);
    code.pop_back();

    code.push_back(1);
    printCodes(root->right, code);
    code.pop_back();
}

void huffmanCoding(vector<char> &chars, vector<int> &freq) {
    priority_queue<Node *, vector<Node *>, CompareNodes> heap;

    for (size_t i = 0; i < chars.size(); i++)
        heap.push(new Node(chars[i], freq[i], nullptr, nullptr));

    while (heap.size() > 1) {
        Node *left = heap.top();
        heap.pop();
        Node *right = heap.top();
        heap.pop();
        heap.push(new Node('$', left->freq + right->freq, left, right));
    }

    Node *root = heap.top();
    vector<int> code;
    printCodes(root, code);
}

int main() {
    vector<char> chars = {'a', 'b', 'c', 'd', 'e', 'f'};
    vector<int> freq = {5, 9, 12, 13, 16, 45};

    huffmanCoding(chars, freq);
    return 0;
}
