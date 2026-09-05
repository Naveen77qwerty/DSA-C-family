#include <iostream>
#include <vector>

#include "../../data_structures/non-linear/Graphs/AdjacencyListGraph.cpp"
using namespace std;

void DFSUtil(Graph &graph, int vertex, vector<bool> &visited) {
    visited[vertex] = true;
    cout << vertex << " ";

    for (int neighbor : graph.getAdjList(vertex))
        if (!visited[neighbor])
            DFSUtil(graph, neighbor, visited);
}

void DFS(Graph &graph, int start) {
    vector<bool> visited(graph.getNumVertices(), false);
    DFSUtil(graph, start, visited);
    cout << endl;
}
