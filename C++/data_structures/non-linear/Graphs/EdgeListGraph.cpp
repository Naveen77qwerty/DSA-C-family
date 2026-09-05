#include <iostream>
#include <vector>
using namespace std;

class Edge
{
public:
    int src, dest;

    Edge(int s, int d) : src(s), dest(d) {}
};

class Graph
{
private:
    int numVertices;
    vector<Edge> edges;

public:
    Graph(int vertices) : numVertices(vertices) {}

    void addEdge(int src, int dest) { edges.push_back(Edge(src, dest)); }

    void display()
    {
        for (Edge &e : edges)
            cout << e.src << " - " << e.dest << endl;
    }

    int getNumVertices() const { return numVertices; }

    const vector<Edge> &getEdges() const { return edges; }
};
