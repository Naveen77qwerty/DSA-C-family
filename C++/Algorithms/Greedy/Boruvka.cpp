#include <iostream>
#include <vector>

#include "../../data_structures/non-linear/Graphs/WeightedGraph.cpp"
using namespace std;

int find(vector<int> &parent, int i) {
    while (parent[i] != i)
        i = parent[i];
    return i;
}

void unionSets(vector<int> &parent, vector<int> &rank, int x, int y) {
    if (rank[x] < rank[y]) {
        parent[x] = y;
    } else if (rank[x] > rank[y]) {
        parent[y] = x;
    } else {
        parent[y] = x;
        rank[x]++;
    }
}

void boruvka(Graph &graph) {
    int numVertices = graph.getNumVertices();
    const vector<Edge> &edges = graph.getEdges();

    vector<int> parent(numVertices), rank(numVertices, 0);
    for (int i = 0; i < numVertices; i++)
        parent[i] = i;

    int numComponents = numVertices;
    int totalWeight = 0;

    while (numComponents > 1) {
        vector<int> cheapest(numVertices, -1);

        for (size_t i = 0; i < edges.size(); i++) {
            const Edge &e = edges[i];
            int set1 = find(parent, e.src);
            int set2 = find(parent, e.dest);

            if (set1 == set2)
                continue;

            if (cheapest[set1] == -1 || edges[cheapest[set1]].weight > e.weight)
                cheapest[set1] = i;
            if (cheapest[set2] == -1 || edges[cheapest[set2]].weight > e.weight)
                cheapest[set2] = i;
        }

        for (int i = 0; i < numVertices; i++) {
            if (cheapest[i] == -1)
                continue;

            const Edge &e = edges[cheapest[i]];
            int set1 = find(parent, e.src);
            int set2 = find(parent, e.dest);

            if (set1 != set2) {
                cout << e.src << " - " << e.dest << " : " << e.weight << endl;
                totalWeight += e.weight;
                unionSets(parent, rank, set1, set2);
                numComponents--;
            }
        }
    }

    cout << "Total weight: " << totalWeight << endl;
}

int main() {
    Graph graph(5);
    graph.addEdge(0, 1, 2);
    graph.addEdge(0, 3, 6);
    graph.addEdge(1, 2, 3);
    graph.addEdge(1, 3, 8);
    graph.addEdge(1, 4, 5);
    graph.addEdge(2, 4, 7);
    graph.addEdge(3, 4, 9);

    boruvka(graph);
    return 0;
}
