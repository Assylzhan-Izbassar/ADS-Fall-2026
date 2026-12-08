#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair<int, int> pii;

// class Edge {
// public:
//     int u, v, c;
// };

vector<int> dijkstra(int src, vector<vector<pii>>& adj) { // no negative weight!
    int V = adj.size();
    vector<int> dist(V, INT32_MAX);

    priority_queue<pii, vector<pii>, greater<pii>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        pii top = pq.top();
        int c = top.first;
        int u = top.second;

        pq.pop();

        if (dist[u] < c) continue;

        for (pii& neigh: adj[u]) {
            int v = neigh.first;
            int w = neigh.second;

            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w; // relaxed
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pii>> adj(n);
    int u, v, w;
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        u--;
        v--;

        adj[u].push_back({v, w}); 
        adj[v].push_back({u, w}); 
    }

    vector<int> res = dijkstra(0, adj);

    for (int& x: res) {
        cout << x << " ";
    }
    cout << endl;

    return 0; 
}