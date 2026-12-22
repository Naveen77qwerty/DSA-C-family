// Rope.
// A binary tree that stores a long string as pieces. Leaves hold short
// chunks of text; each internal node stores the "weight" = total length of
// its LEFT subtree, which is enough to navigate by index.
// Why bother: with a plain array, inserting into / splitting / joining a
// huge string copies everything (O(n)). A rope concatenates by creating
// one new node (O(1)) and splits by cutting a path (O(log n) on a
// balanced rope). Text editors use this idea for large documents.
// This demo does not rebalance, so the log n bounds assume a balanced tree.
#include <iostream>
#include <string>
using namespace std;

struct Rope {
    Rope *left = nullptr, *right = nullptr;
    string text;     // used only on leaves
    int weight = 0;  // leaf: its length; internal: length of the left subtree
    bool isLeaf() const { return !left && !right; }
};

Rope *leaf(const string &s) {
    Rope *r = new Rope;
    r->text = s;
    r->weight = s.size();
    return r;
}

int length(const Rope *r) {
    if (!r)
        return 0;
    return r->isLeaf() ? r->weight : r->weight + length(r->right);
}

Rope *concat(Rope *a, Rope *b) {
    if (!a)
        return b;
    if (!b)
        return a;
    Rope *r = new Rope;
    r->left = a;
    r->right = b;
    r->weight = length(a);
    return r;
}

char charAt(const Rope *r, int i) {
    while (!r->isLeaf()) {
        if (i < r->weight) {
            r = r->left;
        } else {
            i -= r->weight;
            r = r->right;
        }
    }
    return r->text[i];
}

// split into [0, i) and [i, end); either side may be nullptr
void split(Rope *r, int i, Rope *&outLeft, Rope *&outRight) {
    if (!r) {
        outLeft = outRight = nullptr;
    } else if (r->isLeaf()) {
        if (i <= 0) {
            outLeft = nullptr;
            outRight = r;
        } else if (i >= r->weight) {
            outLeft = r;
            outRight = nullptr;
        } else {
            outLeft = leaf(r->text.substr(0, i));
            outRight = leaf(r->text.substr(i));
            delete r;
        }
    } else if (i < r->weight) {  // cut falls in the left subtree
        Rope *a, *b;
        split(r->left, i, a, b);
        outLeft = a;
        outRight = concat(b, r->right);
        delete r;
    } else {  // cut falls at or after the left subtree's end
        Rope *a, *b;
        split(r->right, i - r->weight, a, b);
        outLeft = concat(r->left, a);
        outRight = b;
        delete r;
    }
}

void freeRope(Rope *r) {
    if (!r)
        return;
    freeRope(r->left);
    freeRope(r->right);
    delete r;
}

Rope *insert(Rope *r, int i, const string &s) {
    Rope *a, *b;
    split(r, i, a, b);
    return concat(concat(a, leaf(s)), b);
}

// removes [i, i+len)
Rope *erase(Rope *r, int i, int len) {
    Rope *a, *b, *mid, *c;
    split(r, i, a, b);
    split(b, len, mid, c);
    freeRope(mid);  // discard the middle piece
    return concat(a, c);
}

void print(const Rope *r) {
    if (!r)
        return;
    if (r->isLeaf()) {
        cout << r->text;
    } else {
        print(r->left);
        print(r->right);
    }
}

int main() {
    Rope *r = concat(leaf("Hello, "), leaf("world"));
    cout << "Rope: ";
    print(r);
    cout << "\nLength: " << length(r) << ", char at 7: " << charAt(r, 7) << "\n";

    r = insert(r, 5, " there");
    cout << "After insert: ";
    print(r);

    r = erase(r, 5, 6);
    cout << "\nAfter erase:  ";
    print(r);
    cout << "\n";

    freeRope(r);
    return 0;
}
