#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph
{
private:
    int numVertices;
    vector<vector<int>> matrix;
    vector<bool> visited;

    void resetVisited() { fill(visited.begin(), visited.end(), false); }

    void DFSUtil(int vertex)
    {
        visited[vertex] = true;
        cout << vertex << " ";

        for (int i = 0; i < numVertices; i++)
            if (matrix[vertex][i] && !visited[i])
                DFSUtil(i);
    }

public:
    Graph(int vertices)
        : numVertices(vertices),
          matrix(vertices, vector<int>(vertices, 0)),
          visited(vertices, false) {}

    void addEdge(int src, int dest)
    {
        matrix[src][dest] = 1;
        matrix[dest][src] = 1;
    }

    void display()
    {
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numVertices; j++)
                cout << matrix[i][j] << " ";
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

            for (int i = 0; i < numVertices; i++)
            {
                if (matrix[curr][i] && !visited[i])
                {
                    visited[i] = true;
                    q.push(i);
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
