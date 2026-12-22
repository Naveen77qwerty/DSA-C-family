// Cycle detection in an undirected graph, via both DFS and BFS.
// In an undirected graph every edge is seen from both ends, so simply
// meeting a visited neighbour is not a cycle - it is usually just the edge
// we came along. Track each vertex's parent: a visited neighbour that is
// NOT the parent means a second route to it, i.e. a cycle.
// Both versions are O(V + E); they loop over all vertices to cover
// disconnected graphs.
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

    bool dfsCycle(int u, int parent, vector<bool> &visited) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) {
                if (dfsCycle(v, u, visited))
                    return true;
            } else if (v != parent) {
                return true;
            }
        }
        return false;
    }

    bool bfsCycle(int start, vector<bool> &visited) {
        vector<int> parent(V, -1);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    q.push(v);
                } else if (v != parent[u]) {
                    return true;
                }
            }
        }
        return false;
    }

public:
    Graph(int V) : V(V), adj(V) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bool hasCycleDFS() {
        vector<bool> visited(V, false);
        for (int i = 0; i < V; i++)
            if (!visited[i] && dfsCycle(i, -1, visited))
                return true;
        return false;
    }

    bool hasCycleBFS() {
        vector<bool> visited(V, false);
        for (int i = 0; i < V; i++)
            if (!visited[i] && bfsCycle(i, visited))
                return true;
        return false;
    }
};

int main() {
    // a path 0-1-2-3 and a separate edge 4-5: a forest, no cycle
    Graph g(6);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(4, 5);
    cout << "Forest  - DFS: " << (g.hasCycleDFS() ? "cycle" : "no cycle")
         << ", BFS: " << (g.hasCycleBFS() ? "cycle" : "no cycle") << "\n";

    // closing 3-0 makes the cycle 0-1-2-3
    g.addEdge(3, 0);
    cout << "Cycle   - DFS: " << (g.hasCycleDFS() ? "cycle" : "no cycle")
         << ", BFS: " << (g.hasCycleBFS() ? "cycle" : "no cycle") << "\n";
    return 0;
}
