#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;

    Node(int val) : data(val), next(nullptr) {}
};

class SinglyLinkedList
{
private:
    Node *head;
    Node *tail;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr) {} // Constructor
    ~SinglyLinkedList()
    { // Destrcutor
        Node *currNode = head;
        while (currNode != nullptr)
        {
            Node *nextNode = currNode->next;
            delete currNode;
            currNode = nextNode;
        }
        head = tail = nullptr;
    }

    void insertFirst(int data)
    {
        Node *newNode = new Node(data);
        newNode->next = head;
        head = newNode;
    }

    void insertLast(int data)
    {
        Node *newNode = new Node(data);
        if (head == nullptr)
        {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        tail = newNode;
    }

    void inserAt(int pos, int data)
    {
        if (pos == 0)
            return insertFirst(data);

        Node *tempNode = head;
        for (int i = 0; i < pos - 1 && tempNode != nullptr; i++)
            tempNode = tempNode->next;

        if (tempNode != nullptr)
        {
            cout << "Position out of range" << endl;
        }

        Node *newNode = new Node(data);
        newNode->next = tempNode->next;
        tempNode->next = newNode;
    }

    void insertAfter(int Nodedata, int data)
    {
        Node *newNode = new Node(data);
        if (head == nullptr)
        {
            cout << "Empty Linked List" << endl;
            return;
        }

        Node *tempNode = head;
        while (tempNode != nullptr && tempNode->data != Nodedata)
            tempNode = tempNode->next;

        if (tempNode == nullptr)
        {
            cout << "Node with given data: " << Nodedata << "Not Found" << endl;
            return;
        }

        newNode->next = tempNode->next;
        tempNode->next = newNode;
    }

    void deleteFirst()
    {
        if (isEmpty())
            return;
        Node *tempNode = head;
        head = head->next;
        cout << "Deleted value: " << tempNode->data << endl;
        delete tempNode; // check this
    }

    void deleteLast()
    {
        if (isEmpty())
            return;
        if (head == tail)
        {
            cout << "Deleted value: " << head->data << endl;
            head = tail = nullptr;
            return;
        }
        Node *tempNode = head;
        head = head->next;

        cout << "Deleted value: " << tempNode->data << endl;
        delete tempNode;
    }

    void deleteAt(int pos)
    {
        if (isEmpty())
        {
            cout << "Empty Linkedlist" << endl;
            return;
        }
        if (pos == 0)
            return deleteFirst();

        Node *tempNode = head;
        for (int i = 0; i < pos - 1 && tempNode->next != nullptr; i++)
            tempNode = tempNode->next;

        if (tempNode->next == nullptr)
        {
            cout << "Position out of range" << endl;
            return;
        }

        Node *toDelete = tempNode->next;
        tempNode->next = tempNode->next->next;
        cout << "Deleted value: " << toDelete->data << endl;
        delete toDelete;
    }

    void deleteKey(int deleteData)
    {
        if (isEmpty())
            return;
        Node *tempNode = head;
        if (tempNode->data == deleteData)
        {
            Node *toDelete = head;
            tempNode = tempNode->next;
            cout << "Deleted value: " << toDelete->data;
            delete toDelete;
            return;
        }

        Node *prev = head;
        Node *toDelete = head->next;
        while (toDelete != nullptr && toDelete->data != deleteData)
        {
            prev = toDelete;
            toDelete = toDelete->next;
        }
        if (toDelete == nullptr)
        {
            cout << "Node with given data: " << toDelete->data << "Not Found" << endl;
            return;
        }
        prev->next = toDelete->next;
        cout << "Deleted value: " << toDelete->data << endl;
        delete toDelete;
        return;
    }

    int getSize()
    {
        int size = 0;
        Node *tempNode = head;
        while (tempNode != nullptr)
        {
            size++;
            tempNode = tempNode->next;
        }
        return size;
    }
    void traverse()
    {
        Node *tempNode = head;
        while (tempNode != nullptr)
        {
            cout << tempNode->data;
            if (tempNode != nullptr)
                cout << " -> ";
            tempNode = tempNode->next;
        }
        cout << endl;
    }

    void update(int updateValue, int newData)
    {
        Node *tempNode = search(updateValue);
        if (tempNode != nullptr)
        {
            tempNode->data = newData;
            cout << "Value of " << newData << "has been updated to" << updateValue << endl;
        }
        cout << "Value not updated\n";
    }

    Node *search(int searchData)
    {
        if (head == nullptr)
        {
            cout << "Empty Linked List";
            return nullptr;
        }
        Node *searchNode = head;
        int pos = 0;
        while (searchNode != nullptr)
        {
            if (searchNode->data == searchData)
            {
                cout << "Data" << searchNode->data << "found at position" << pos;
                return searchNode;
            }
            searchNode = searchNode->next;
            pos++;
        }
        cout << "Data Not Found: " << searchData << endl;
        return nullptr;
    }

    int getAtIndex(int index)
    {
        int indexCounter = 0;
        Node *tempNode = head;
        while (tempNode != nullptr)
        {
            if (index == indexCounter)
                return head->data;
            head = head->next;
            indexCounter++;
        }
        cout << "Index out of range\n";
    }

    bool isEmpty() { return head == nullptr; }

    void reverse()
    {
        if (isEmpty())
            return;
        Node *prevNode = nullptr;
        Node *currentNode = head;
        Node *nextNode = nullptr;

        while (currentNode != nullptr)
        {
            nextNode = currentNode->next;
            currentNode->next = prevNode;
            prevNode = currentNode;
            currentNode = nextNode;
        }
        head = prevNode;
        cout << "Reversed\n";
    }

    Node *copy(Node *headCopy, Node *tailCopy)
    {
        if (headCopy != nullptr)
            cout << "Warning: destination list not empty. Copy append to existing";

        Node *tempNode = head;
        while (tempNode != nullptr)
        {
            Node *newNode = new Node(tempNode->data);
            if (headCopy == nullptr)
            {
                headCopy = tailCopy = newNode;
                return;
            }
            tailCopy->next = newNode;
            tailCopy = newNode;
            tempNode = tempNode->next;
        }
        return headCopy;
    }

    Node *findMiddle()
    {
        if (head == nullptr)
        {
            cout << "List is Empty";
            return nullptr;
        }
        Node *fast = head;
        Node *slow = slow;
        while (fast != nullptr && fast->next != nullptr)
        {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }
    int first()
    {
        if (isEmpty())
            cout << "Empty LinkedList";
        return head->data;
    }

    int first()
    {
        if (isEmpty())
            cout << "Empty LinkedList";
        return tail->data;
    }
};