#include <iostream>
#include <vector>
#include <utility>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

int prim(int V, vector<vector<pii>>& adj, int src) {
    vector<bool> visited(V);
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    vector<int> parent(V);
    vector<int> key(V, INT32_MAX); // minimum weights

    pq.push({0, src});

    int mstWeight = 0;
    vector<pii> mst;

    while(!pq.empty()) {
        pii top = pq.top();
        pq.pop();

        int w = top.first;
        int u = top.second;

        if (visited[u]) continue;
        visited[u] = true;
        
        mstWeight += w;
        if (w != 0) mst.push_back({u, w});

        for (pii& neigh: adj[u]) {
            int v = neigh.first;
            int w = neigh.second;

            if (!visited[v] && w < key[v]) {
                pq.push({w, v});
                parent[v] = u;
                key[v] = w;
            }
        }
    }

    for (pii& v: mst) {
        cout << parent[v.first] << " " << v.first << ": " << v.second << endl;
    }

    return mstWeight; 
}

int main() { 
    int n, m;
    cin >> n >> m;

    int u, v, w;
    vector<vector<pii>> adj(n);
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    cout << prim(n, adj, 0) << endl;

    return 0; 
}