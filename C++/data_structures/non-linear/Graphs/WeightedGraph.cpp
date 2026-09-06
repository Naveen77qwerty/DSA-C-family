#include <iostream>
#include <vector>
using namespace std;

class Edge
{
public:
    int src, dest, weight;

    Edge(int s, int d, int w) : src(s), dest(d), weight(w) {}
};

class Graph
{
private:
    int numVertices;
    vector<Edge> edges;

public:
    Graph(int vertices) : numVertices(vertices) {}

    void addEdge(int src, int dest, int weight) { edges.push_back(Edge(src, dest, weight)); }

    void display()
    {
        for (Edge &e : edges)
            cout << e.src << " - " << e.dest << " : " << e.weight << endl;
    }

    int getNumVertices() const { return numVertices; }

    const vector<Edge> &getEdges() const { return edges; }
};
