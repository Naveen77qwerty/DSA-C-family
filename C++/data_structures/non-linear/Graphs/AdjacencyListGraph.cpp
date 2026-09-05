#include <iostream>
#include <list>
#include <vector>
using namespace std;

class Graph
{
private:
    int numVertices;
    vector<list<int>> adjLists;

public:
    Graph(int vertices) : numVertices(vertices), adjLists(vertices) {}

    void addEdge(int src, int dest)
    {
        adjLists[src].push_back(dest);
        adjLists[dest].push_back(src);
    }

    void display()
    {
        for (int i = 0; i < numVertices; i++)
        {
            cout << i << ": ";
            for (int neighbor : adjLists[i])
                cout << neighbor << " ";
            cout << endl;
        }
    }

    int getNumVertices() const { return numVertices; }

    const list<int> &getAdjList(int vertex) const { return adjLists[vertex]; }
};
