#include <iostream>
#include <vector>
#include <utility>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

void print(vector<int>& arr) {
    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
}

int prim(int V, vector<vector<pii>>& adj, int src) {
    vector<bool> visited(V, false);
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    vector<int> parent(V, -1);
    vector<int> key(V, INT32_MAX);

    int mstWeight = 0;
    vector<pii> mst;

    pq.push({0, src});

    while (!pq.empty()) {
        pii e = pq.top();
        int u = e.second;
        int w = e.first;
        pq.pop();

        if (visited[u]) continue;
        
        visited[u] = true;
        mstWeight += w;
        if (w != 0) mst.push_back({u, w});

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

    for (pii& edge: mst) {
        int v = edge.first;
        int w = edge.second;
        cout << parent[v] << " " << v << ": " << w << endl;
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