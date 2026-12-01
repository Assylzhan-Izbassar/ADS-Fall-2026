#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

void print(vector<int>& arr) {
    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
}

class DSU {
private:
    vector<int> parent, rank;
public:
    DSU(int V) {
        parent.resize(V);
        rank.resize(V, 0);

        for (int i=0; i < V; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) {
        if (v == parent[v]) return v;
        return parent[v] = find(parent[v]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a != b) {
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) rank[a]++;
        }
    }
};

class Edge {
public:
    int u, v, w;
};

bool comp(const Edge& a, const Edge& b) {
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

    for (Edge& e: mst) {
        cout << e.u << " " << e.v << ": " << e.w << endl;
    }

    return mstWeight;
}

void solution1() {
    int n, m;
    cin >> n >> m;

    int u, v, w;
    vector<Edge> edges;
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    cout << kruskal(n, edges) << endl;
}


int prim(int V, vector<vector<pii>>& adj, int src=0) {
    vector<bool> visited(V, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<int> parent(V, -1);
    vector<int> key(V, INT32_MAX);

    pq.push({0, src});

    int mstWeight = 0;
    vector<pii> mst;

    while(!pq.empty()) {
        pii edge = pq.top();
        int w = edge.first;
        int u = edge.second;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;
        mstWeight += w;

        if (w) mst.push_back({u, w});

        for (pii& edge: adj[u]) {
            int v = edge.first;
            int w = edge.second;

            if (!visited[v] && w < key[v]) {
                key[v] = w;
                pq.push({w, v});
                parent[v] = u;
            }
        }
    }

    for (int u=0; u < mst.size(); ++u) {
        pii& edge = mst[u];
        int v = edge.first;
        int w = edge.second;

        cout << parent[v] << " " << v << ": " << w << endl;
    }

    return mstWeight;
}

void solution2() {
    int n, m;
    cin >> n >> m;

    int u, v, w;
    vector<vector<pii>> adj(n);
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    cout << prim(n, adj) << endl;
}

int main() {
    solution2();
    return 0; 
}