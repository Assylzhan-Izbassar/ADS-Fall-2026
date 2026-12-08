#include <iostream>
#include <vector>

using namespace std;

class DSU {
private:
    vector<int> parent;
public:
    DSU(int n) { // n is a # of vertices
        parent.resize(n);
        for (int i=0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) { // root
        while (parent[v] != v) {
            v = parent[v];
        }
        return v;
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

class Edge {
public:
    int u, v, w;
};

bool comp(Edge& a, Edge& b) {
    return a.w < b.w;
}

int kruskal(int n, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), comp); // (1)

    DSU dsu(n);

    int mstWeight = 0;
    vector<Edge> mst;

    for (Edge& edge: edges) { // (2)
        if (dsu.find(edge.u) != dsu.find(edge.v)) { // (2)
            mstWeight += edge.w;
            mst.push_back(edge);

            dsu.unite(edge.u, edge.v); // (3)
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

    vector<Edge> edges;

    int u, v, w;
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    cout << kruskal(n, edges) << endl;

    return 0; 
}