#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class DSU {
    vector<int> parent;
public:
    DSU(int V) { // V is # vertices
        parent.resize(V);

        for (int i=0; i < V; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) {
        // this method will return the root of set;
        if (parent[v] == v) {
            return v;
        }
        return find(parent[v]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        
        if (a != b) {
            parent[b] = a;
        }
    }

    void printState() {
        for (int& x: parent) {
            cout << x << " ";
        }
        cout << endl;
    }
};

struct Edge {
    int u, v, w;
};

bool comp(Edge& e1, Edge& e2) {
    return e1.w < e2.w;
}

int kruskal(int V, vector<Edge>& edges) {
    DSU dsu(V);
    sort(edges.begin(), edges.end(), comp);

    int mstWeight = 0;
    vector<Edge> mst;

    for (Edge& edge: edges) {
        if (dsu.find(edge.u) != dsu.find(edge.v)) {
            dsu.unite(edge.u, edge.v);
            mstWeight += edge.w;
            mst.push_back(edge);
        }
    }

    for (Edge& edge: mst) {
        cout << edge.u << " " << edge.v << ": " << edge.w << endl;
    }

    return mstWeight;
}

int main() {
    int n, m;
    cin >> n >> m;

    int u, v, w;
    vector<Edge> edges;
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    cout << kruskal(n, edges) << endl;

    return 0; 
}