#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

class PriorityQueue
{
private:
    Node *root;

    Node *insert(Node *node, int data)
    {
        if (node == nullptr)
            return new Node(data);

        if (data < node->data)
            node->left = insert(node->left, data);
        else
            node->right = insert(node->right, data);

        return node;
    }

    Node *findMax(Node *node)
    {
        while (node != nullptr && node->right != nullptr)
            node = node->right;
        return node;
    }

    Node *deleteMax(Node *node)
    {
        if (node->right == nullptr)
        {
            Node *left = node->left;
            delete node;
            return left;
        }
        node->right = deleteMax(node->right);
        return node;
    }

    void inorder(Node *node)
    {
        if (node == nullptr)
            return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void destroy(Node *node)
    {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    PriorityQueue() : root(nullptr) {}

    ~PriorityQueue() { destroy(root); }

    bool isEmpty() { return root == nullptr; }

    void insert(int data) { root = insert(root, data); }

    int peekMax()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return -1;
        }
        return findMax(root)->data;
    }

    int extractMax()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return -1;
        }
        int maxValue = findMax(root)->data;
        root = deleteMax(root);
        return maxValue;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }
        inorder(root);
        cout << endl;
    }
};
