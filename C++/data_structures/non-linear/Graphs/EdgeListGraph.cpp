#include <iostream>
#include <queue>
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

    void DFSUtil(int vertex, vector<bool> &visited)
    {
        visited[vertex] = true;
        cout << vertex << " ";

        for (Edge &e : edges)
        {
            int neighbor = -1;
            if (e.src == vertex)
                neighbor = e.dest;
            else if (e.dest == vertex)
                neighbor = e.src;

            if (neighbor != -1 && !visited[neighbor])
                DFSUtil(neighbor, visited);
        }
    }

public:
    Graph(int vertices) : numVertices(vertices) {}

    void addEdge(int src, int dest) { edges.push_back(Edge(src, dest)); }

    void display()
    {
        for (Edge &e : edges)
            cout << e.src << " - " << e.dest << endl;
    }

    void BFS(int start)
    {
        vector<bool> visited(numVertices, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            cout << curr << " ";

            for (Edge &e : edges)
            {
                int neighbor = -1;
                if (e.src == curr)
                    neighbor = e.dest;
                else if (e.dest == curr)
                    neighbor = e.src;

                if (neighbor != -1 && !visited[neighbor])
                {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl;
    }

    void DFS(int start)
    {
        vector<bool> visited(numVertices, false);
        DFSUtil(start, visited);
        cout << endl;
    }
};
