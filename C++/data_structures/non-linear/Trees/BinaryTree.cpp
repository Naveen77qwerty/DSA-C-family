#include <iostream>
#include <queue>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

class BinaryTree
{
private:
    Node *root;

    void insertLevelOrder(Node *root, int data)
    {
        queue<Node *> q;
        q.push(root);
        while (!q.empty())
        {
            Node *curr = q.front();
            q.pop();

            if (curr->left == nullptr)
            {
                curr->left = new Node(data);
                return;
            }
            else
                q.push(curr->left);

            if (curr->right == nullptr)
            {
                curr->right = new Node(data);
                return;
            }
            else
                q.push(curr->right);
        }
    }

    void preorder(Node *node)
    {
        if (node == nullptr)
            return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void inorder(Node *node)
    {
        if (node == nullptr)
            return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void postorder(Node *node)
    {
        if (node == nullptr)
            return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    int height(Node *node)
    {
        if (node == nullptr)
            return 0;
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);
        return 1 + max(leftHeight, rightHeight);
    }

    int countNodes(Node *node)
    {
        if (node == nullptr)
            return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    Node *find(Node *node, int data)
    {
        if (node == nullptr || node->data == data)
            return node;

        Node *found = find(node->left, data);
        if (found != nullptr)
            return found;

        return find(node->right, data);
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
    BinaryTree() : root(nullptr) {}

    ~BinaryTree() { destroy(root); }

    void insert(int data)
    {
        if (root == nullptr)
        {
            root = new Node(data);
            return;
        }
        insertLevelOrder(root, data);
    }

    void levelOrder()
    {
        if (root == nullptr)
        {
            cout << "Empty Tree\n";
            return;
        }

        queue<Node *> q;
        q.push(root);
        while (!q.empty())
        {
            Node *curr = q.front();
            q.pop();
            cout << curr->data << " ";

            if (curr->left != nullptr)
                q.push(curr->left);
            if (curr->right != nullptr)
                q.push(curr->right);
        }
        cout << endl;
    }

    void preorder()
    {
        preorder(root);
        cout << endl;
    }

    void inorder()
    {
        inorder(root);
        cout << endl;
    }

    void postorder()
    {
        postorder(root);
        cout << endl;
    }

    int height() { return height(root); }

    int countNodes() { return countNodes(root); }

    bool search(int data) { return find(root, data) != nullptr; }

    bool isEmpty() { return root == nullptr; }
};
