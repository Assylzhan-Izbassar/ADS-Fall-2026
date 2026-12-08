#include <iostream>
#include <vector>

using namespace std;

void print(vector<int>& arr) {
    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
}


class DSU {
private:
    vector<int> parent;
public:
    DSU(int n) { // n - number of vertices
        parent.resize(n);

        for (int i=0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) {
        if (parent[v] == v)
            return v;
        return parent[v] = find(parent[v]); 
    }

    void unite(int a, int b) {
        a = find(a); // root of a contains
        b = find(b); // root of b contains

        if (a != b) {
            parent[b] = a;
        }
    }

    void print() {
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

int kruskal(int V, vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), comp);
    DSU dsu(V);
    
    int mstWeight = 0;
    vector<Edge> mst;

    for (Edge& e: edges) {
        if (dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);
            mstWeight += e.w;
            mst.push_back(e);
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