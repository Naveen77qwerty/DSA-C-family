#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    int height;
    Node *left;
    Node *right;

    Node(int val) : data(val), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree
{
private:
    Node *root;

    int height(Node *node) { return node == nullptr ? 0 : node->height; }

    int getBalance(Node *node)
    {
        return node == nullptr ? 0 : height(node->left) - height(node->right);
    }

    void updateHeight(Node *node)
    {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    Node *rotateRight(Node *y)
    {
        Node *x = y->left;
        Node *t2 = x->right;

        x->right = y;
        y->left = t2;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node *rotateLeft(Node *x)
    {
        Node *y = x->right;
        Node *t2 = y->left;

        y->left = x;
        x->right = t2;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node *rebalance(Node *node)
    {
        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0)
            return rotateRight(node);

        if (balance > 1 && getBalance(node->left) < 0)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0)
            return rotateLeft(node);

        if (balance < -1 && getBalance(node->right) > 0)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node *insert(Node *node, int data)
    {
        if (node == nullptr)
            return new Node(data);

        if (data < node->data)
            node->left = insert(node->left, data);
        else if (data > node->data)
            node->right = insert(node->right, data);
        else
            return node;

        return rebalance(node);
    }

    Node *findMin(Node *node)
    {
        while (node != nullptr && node->left != nullptr)
            node = node->left;
        return node;
    }

    Node *deleteNode(Node *node, int key)
    {
        if (node == nullptr)
            return nullptr;

        if (key < node->data)
        {
            node->left = deleteNode(node->left, key);
        }
        else if (key > node->data)
        {
            node->right = deleteNode(node->right, key);
        }
        else
        {
            if (node->left == nullptr || node->right == nullptr)
            {
                Node *temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }

            Node *successor = findMin(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data);
        }

        return rebalance(node);
    }

    Node *find(Node *node, int key)
    {
        if (node == nullptr || node->data == key)
            return node;

        if (key < node->data)
            return find(node->left, key);
        return find(node->right, key);
    }

    void inorder(Node *node)
    {
        if (node == nullptr)
            return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node *node)
    {
        if (node == nullptr)
            return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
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
    AVLTree() : root(nullptr) {}

    ~AVLTree() { destroy(root); }

    void insert(int data) { root = insert(root, data); }

    void remove(int key) { root = deleteNode(root, key); }

    bool search(int key) { return find(root, key) != nullptr; }

    int height() { return height(root); }

    void inorder()
    {
        inorder(root);
        cout << endl;
    }

    void preorder()
    {
        preorder(root);
        cout << endl;
    }
};
