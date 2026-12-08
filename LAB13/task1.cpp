#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

bool byWeight(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

class Graph {
private:
    int V;
    vector< vector< pair<int,int> > > adj;
    vector<Edge> edges;

    int find(vector<int>& parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

public:
    Graph(int n) : V(n), adj(n) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
        Edge e;
        e.u = u;
        e.v = v;
        e.w = w;
        edges.push_back(e);
    }

    void display() {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < V; i++) {
            cout << i << " -> ";
            for (int j = 0; j < (int)adj[i].size(); j++)
                cout << "(" << adj[i][j].first << ", w=" << adj[i][j].second << ") ";
            cout << endl;
        }
    }

    int prim(vector<Edge>& result) {
        const int INF = 1000000000;
        vector<int> key(V, INF);
        vector<int> parent(V, -1);
        vector<bool> inMST(V, false);
        key[0] = 0;
        int total = 0;

        for (int count = 0; count < V; count++) {
            int u = -1;
            for (int i = 0; i < V; i++)
                if (!inMST[i] && (u == -1 || key[i] < key[u])) u = i;
            if (key[u] == INF) break;

            inMST[u] = true;
            if (parent[u] != -1) {
                Edge e;
                e.u = parent[u];
                e.v = u;
                e.w = key[u];
                result.push_back(e);
                total += key[u];
            }
            for (int j = 0; j < (int)adj[u].size(); j++) {
                int v = adj[u][j].first;
                int w = adj[u][j].second;
                if (!inMST[v] && w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                }
            }
        }
        return total;
    }

    int kruskal(vector<Edge>& result) {
        vector<Edge> sorted = edges;
        stable_sort(sorted.begin(), sorted.end(), byWeight);

        vector<int> parent(V);
        for (int i = 0; i < V; i++) parent[i] = i;

        int total = 0;
        for (int i = 0; i < (int)sorted.size() && (int)result.size() < V - 1; i++) {
            int a = find(parent, sorted[i].u);
            int b = find(parent, sorted[i].v);
            if (a != b) {
                parent[a] = b;
                result.push_back(sorted[i]);
                total += sorted[i].w;
            }
        }
        return total;
    }
};

void printEdges(const vector<Edge>& r) {
    for (int i = 0; i < (int)r.size(); i++)
        cout << r[i].u << " - " << r[i].v << "  (w=" << r[i].w << ")" << endl;
}

bool sameEdgeSet(const vector<Edge>& a, const vector<Edge>& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < (int)a.size(); i++) {
        bool found = false;
        for (int j = 0; j < (int)b.size(); j++) {
            if ((a[i].u == b[j].u && a[i].v == b[j].v) ||
                (a[i].u == b[j].v && a[i].v == b[j].u)) {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

int main() {
    int N, E;
    cout << "Enter number of vertices: ";
    cin >> N;
    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(N);
    cout << "Enter edges (u v weight):" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u < 0 || u >= N || v < 0 || v >= N) {
            cout << "Invalid edge, enter again." << endl;
            i--;
            continue;
        }
        g.addEdge(u, v, w);
    }

    cout << endl;
    g.display();

    vector<Edge> primEdges, kruskalEdges;

    cout << endl << "Prim's MST:" << endl;
    int primCost = g.prim(primEdges);
    printEdges(primEdges);
    cout << "Total cost (Prim): " << primCost << endl;

    cout << endl << "Kruskal's MST:" << endl;
    int kruskalCost = g.kruskal(kruskalEdges);
    printEdges(kruskalEdges);
    cout << "Total cost (Kruskal): " << kruskalCost << endl;

    cout << endl << "Comparison:" << endl;
    if (primCost == kruskalCost) cout << "MST cost is the same in both algorithms" << endl;
    else cout << "MST cost is different" << endl;

    if (sameEdgeSet(primEdges, kruskalEdges)) cout << "Edge sets are identical" << endl;
    else cout << "Edge sets are different" << endl;

    return 0;
}