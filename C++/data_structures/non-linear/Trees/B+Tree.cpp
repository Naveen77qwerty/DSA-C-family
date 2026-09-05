#include <iostream>
using namespace std;

const int ORDER = 4; // Max children per internal node (max keys = ORDER-1)

class BPlusTreeNode
{
public:
    int keys[ORDER - 1];
    BPlusTreeNode *children[ORDER]; // used by internal nodes
    BPlusTreeNode *next;            // leaf chain, used by leaf nodes
    int numKeys;
    bool isLeaf;

    BPlusTreeNode(bool leaf) : next(nullptr), numKeys(0), isLeaf(leaf)
    {
        for (int i = 0; i < ORDER; i++)
            children[i] = nullptr;
    }
};

class BPlusTree
{
private:
    BPlusTreeNode *root;

    BPlusTreeNode *findLeaf(int key)
    {
        BPlusTreeNode *curr = root;
        while (!curr->isLeaf)
        {
            int i = 0;
            while (i < curr->numKeys && key >= curr->keys[i])
                i++;
            curr = curr->children[i];
        }
        return curr;
    }

    void insertIntoNode(BPlusTreeNode *node, int index, int key, BPlusTreeNode *right)
    {
        for (int i = node->numKeys; i > index; i--)
            node->keys[i] = node->keys[i - 1];
        for (int i = node->numKeys + 1; i > index + 1; i--)
            node->children[i] = node->children[i - 1];

        node->keys[index] = key;
        node->children[index + 1] = right;
        node->numKeys++;
    }

    BPlusTreeNode *splitInternal(BPlusTreeNode *node, int &upKey)
    {
        int mid = node->numKeys / 2;
        upKey = node->keys[mid];

        BPlusTreeNode *right = new BPlusTreeNode(false);
        right->numKeys = node->numKeys - mid - 1;

        for (int i = 0; i < right->numKeys; i++)
            right->keys[i] = node->keys[mid + 1 + i];
        for (int i = 0; i <= right->numKeys; i++)
            right->children[i] = node->children[mid + 1 + i];

        node->numKeys = mid;
        return right;
    }

    BPlusTreeNode *splitLeaf(BPlusTreeNode *leaf)
    {
        int mid = ORDER / 2;

        BPlusTreeNode *right = new BPlusTreeNode(true);
        right->numKeys = leaf->numKeys - mid;

        for (int i = 0; i < right->numKeys; i++)
            right->keys[i] = leaf->keys[mid + i];

        leaf->numKeys = mid;
        right->next = leaf->next;
        leaf->next = right;
        return right;
    }

    // Recursively inserts `key` into the subtree rooted at `node`. If `node`
    // overflows, splits it and reports the promoted key/child pair via
    // `promotedKey` / `promotedRight` (returns true when a promotion happened).
    bool insertRec(BPlusTreeNode *node, int key, int &promotedKey, BPlusTreeNode *&promotedRight)
    {
        if (node->isLeaf)
        {
            int i = node->numKeys - 1;
            while (i >= 0 && node->keys[i] > key)
            {
                node->keys[i + 1] = node->keys[i];
                i--;
            }
            node->keys[i + 1] = key;
            node->numKeys++;

            if (node->numKeys < ORDER)
                return false;

            BPlusTreeNode *right = splitLeaf(node);
            promotedKey = right->keys[0];
            promotedRight = right;
            return true;
        }

        int i = 0;
        while (i < node->numKeys && key >= node->keys[i])
            i++;

        int childKey;
        BPlusTreeNode *childRight;
        bool childSplit = insertRec(node->children[i], key, childKey, childRight);

        if (!childSplit)
            return false;

        insertIntoNode(node, i, childKey, childRight);

        if (node->numKeys < ORDER)
            return false;

        BPlusTreeNode *right = splitInternal(node, promotedKey);
        promotedRight = right;
        return true;
    }

    void destroy(BPlusTreeNode *node)
    {
        if (node == nullptr)
            return;
        if (!node->isLeaf)
            for (int i = 0; i <= node->numKeys; i++)
                destroy(node->children[i]);
        delete node;
    }

public:
    BPlusTree() : root(nullptr) {}

    ~BPlusTree() { destroy(root); }

    void insert(int key)
    {
        if (root == nullptr)
        {
            root = new BPlusTreeNode(true);
            root->keys[0] = key;
            root->numKeys = 1;
            return;
        }

        int promotedKey;
        BPlusTreeNode *promotedRight;
        bool split = insertRec(root, key, promotedKey, promotedRight);

        if (split)
        {
            BPlusTreeNode *newRoot = new BPlusTreeNode(false);
            newRoot->keys[0] = promotedKey;
            newRoot->children[0] = root;
            newRoot->children[1] = promotedRight;
            newRoot->numKeys = 1;
            root = newRoot;
        }
    }

    bool search(int key)
    {
        if (root == nullptr)
            return false;

        BPlusTreeNode *leaf = findLeaf(key);
        for (int i = 0; i < leaf->numKeys; i++)
            if (leaf->keys[i] == key)
                return true;
        return false;
    }

    // In-order traversal following the leaf chain, which holds every key.
    void traverseLeaves()
    {
        if (root == nullptr)
            return;

        BPlusTreeNode *leaf = root;
        while (!leaf->isLeaf)
            leaf = leaf->children[0];

        while (leaf != nullptr)
        {
            for (int i = 0; i < leaf->numKeys; i++)
                cout << leaf->keys[i] << " ";
            leaf = leaf->next;
        }
        cout << endl;
    }

    void rangeQuery(int low, int high)
    {
        if (root == nullptr)
            return;

        BPlusTreeNode *leaf = findLeaf(low);
        while (leaf != nullptr)
        {
            for (int i = 0; i < leaf->numKeys; i++)
                if (leaf->keys[i] >= low && leaf->keys[i] <= high)
                    cout << leaf->keys[i] << " ";
            leaf = leaf->next;
        }
        cout << endl;
    }
};
