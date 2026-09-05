#include <iostream>
#include <list>
#include <queue>
#include <vector>
using namespace std;

class Graph
{
private:
    int numVertices;
    vector<list<int>> adjLists;
    vector<bool> visited;

    void resetVisited() { fill(visited.begin(), visited.end(), false); }

    void DFSUtil(int vertex)
    {
        visited[vertex] = true;
        cout << vertex << " ";

        for (int neighbor : adjLists[vertex])
            if (!visited[neighbor])
                DFSUtil(neighbor);
    }

public:
    Graph(int vertices) : numVertices(vertices), adjLists(vertices), visited(vertices, false) {}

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

    void BFS(int start)
    {
        resetVisited();
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            cout << curr << " ";

            for (int neighbor : adjLists[curr])
            {
                if (!visited[neighbor])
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
        resetVisited();
        DFSUtil(start);
        cout << endl;
    }
};
