#include <iostream>
#include <vector>
#include <utility>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

int prim(int n, vector<vector<pii>>& adj, int src) {
    vector<bool> visited(n, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq; // {weight, vertex};

    vector<int> parent(n), key(n, INT32_MAX);

    int mstWeight = 0;
    vector<pii> mst;

    // (1) initialize
    pq.push({0, src});
    
    while(!pq.empty()) {
        pii top = pq.top();
        int u = top.second;
        int w = top.first;

        pq.pop();

        if (visited[u]) continue; // (2) check
        visited[u] = true;
        mstWeight += w;

        if (w != 0) mst.push_back({u, w});
        for (pii& neigh: adj[u]) { // (3) loop neighbors
            int v = neigh.first;
            int w = neigh.second;

            if (!visited[v] && w < key[v]) { // (4) process next vertex
                pq.push({w, v});
                parent[v] = u;
                key[v] = w;
            }
        }
    }

    for (pii& x: mst) {
        cout << parent[x.first] << " " << x.first << ": " << x.second << endl;
    }

    return mstWeight;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pii>> adj(n);

    int u, v, w;
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    cout << prim(n, adj, 0) << endl;

    return 0; 
}