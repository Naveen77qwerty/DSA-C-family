#include <climits>
#include <iostream>
#include <vector>

#include "../../data_structures/non-linear/Graphs/WeightedAdjacencyListGraph.cpp"
using namespace std;

int minDistance(vector<int> &dist, vector<bool> &visited, int numVertices) {
    int min = INT_MAX, minIndex = -1;
    for (int v = 0; v < numVertices; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            minIndex = v;
        }
    }
    return minIndex;
}

void printSolution(vector<int> &dist) {
    cout << "Vertex \t Distance from source" << endl;
    for (size_t i = 0; i < dist.size(); i++)
        cout << i << " \t " << dist[i] << endl;
}

void dijkstra(Graph &graph, int src) {
    int numVertices = graph.getNumVertices();
    vector<int> dist(numVertices, INT_MAX);
    vector<bool> visited(numVertices, false);

    dist[src] = 0;

    for (int count = 0; count < numVertices - 1; count++) {
        int u = minDistance(dist, visited, numVertices);
        if (u == -1)
            break;
        visited[u] = true;

        for (auto &[v, weight] : graph.getAdjList(u))
            if (!visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v])
                dist[v] = dist[u] + weight;
    }

    printSolution(dist);
}
