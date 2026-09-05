#include <iostream>
#include <list>
#include <vector>
using namespace std;

class Graph
{
private:
    int numVertices;
    vector<list<pair<int, int>>> adjLists; // {neighbor, weight}

public:
    Graph(int vertices) : numVertices(vertices), adjLists(vertices) {}

    void addEdge(int src, int dest, int weight)
    {
        adjLists[src].push_back({dest, weight});
        adjLists[dest].push_back({src, weight});
    }

    void display()
    {
        for (int i = 0; i < numVertices; i++)
        {
            cout << i << ": ";
            for (auto &[neighbor, weight] : adjLists[i])
                cout << "(" << neighbor << ", " << weight << ") ";
            cout << endl;
        }
    }

    int getNumVertices() const { return numVertices; }

    const list<pair<int, int>> &getAdjList(int vertex) const { return adjLists[vertex]; }
};
