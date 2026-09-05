#include <iostream>
#include <vector>
using namespace std;

class Graph
{
private:
    int numVertices;
    vector<vector<int>> matrix;

public:
    Graph(int vertices) : numVertices(vertices), matrix(vertices, vector<int>(vertices, 0)) {}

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

    int getNumVertices() const { return numVertices; }

    bool hasEdge(int src, int dest) const { return matrix[src][dest] != 0; }
};
