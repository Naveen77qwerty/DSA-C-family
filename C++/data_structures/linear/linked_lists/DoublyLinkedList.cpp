#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *prev;
    Node *next;
    Node(int val) : data(val), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList
{
private:
    Node *head;
    Node *tail;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {} // constrcutor
    ~DoublyLinkedList() {
        //Destrucotr
        Node *currNode = head;
        while (currNode != nullptr)
        {
            Node *nextNode = currNode->next;
            delete currNode;
            currNode = nextNode;
        }
        head = tail = nullptr;
    }

    void insertFirst(int data) {

    }
    
    void insertLast(int data) {

    }

    void insertAt(int data) {

    }

    
};