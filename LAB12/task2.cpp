#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    int V;
    vector< vector<int> > adj;

    void dfs(int v, vector<bool>& visited) {
        visited[v] = true;
        cout << v << " ";
        for (int i = 0; i < (int)adj[v].size(); i++)
            if (!visited[adj[v][i]]) dfs(adj[v][i], visited);
    }

    // a visited neighbour that is not the parent means a cycle
    bool hasCycle(int v, int parent, vector<bool>& visited) {
        visited[v] = true;
        for (int i = 0; i < (int)adj[v].size(); i++) {
            int u = adj[v][i];
            if (!visited[u]) {
                if (hasCycle(u, v, visited)) return true;
            } else if (u != parent) {
                return true;
            }
        }
        return false;
    }

public:
    Graph(int n) : V(n), adj(n) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void display() {
        cout << "Adjacency List:" << endl;
        for (int v = 0; v < V; v++) {
            cout << v << " -> ";
            for (int i = 0; i < (int)adj[v].size(); i++) cout << adj[v][i] << " ";
            cout << endl;
        }
    }

    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "BFS: ";
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";
            for (int i = 0; i < (int)adj[v].size(); i++) {
                int u = adj[v][i];
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << endl;
    }

    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "DFS: ";
        dfs(start, visited);
        cout << endl;
    }

    bool containsCycle() {
        vector<bool> visited(V, false);
        for (int v = 0; v < V; v++)
            if (!visited[v] && hasCycle(v, -1, visited)) return true;
        return false;
    }
};

int main() {
    int N, E;
    cout << "Enter number of vertices: ";
    cin >> N;
    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(N);
    cout << "Enter edges (u v):" << endl;
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= N || v < 0 || v >= N) {
            cout << "Invalid edge, enter again." << endl;
            i--;
            continue;
        }
        g.addEdge(u, v);
    }

    cout << endl;
    g.display();

    int start;
    cout << endl << "Enter starting vertex: ";
    cin >> start;
    while (start < 0 || start >= N) {
        cout << "Invalid vertex, enter again: ";
        cin >> start;
    }

    g.BFS(start);
    g.DFS(start);

    if (g.containsCycle()) cout << "Cycle Detected in Graph" << endl;
    else cout << "No Cycle Found in Graph" << endl;

    return 0;
}
