#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define INF 1e9
typedef pair<int, int> pii;

pair<vector<int>, vector<int>> dijkstra(int src, vector<vector<pii>>& adj) {
    int V = adj.size();
    
    vector<int> dist(V, INF);
    priority_queue<pii, vector<pii>, greater<pii>> minDistPQ;
    vector<int> parent(V);

    minDistPQ.push({0, src});
    dist[src] = 0;
    parent[src] = -1;

    while (!minDistPQ.empty()) {
        pii top = minDistPQ.top();
        int w = top.first;
        int u = top.second;

        minDistPQ.pop();

        if (dist[u] < w) continue;

        for (pii& neigh: adj[u]) {
            int v = neigh.first;
            int w = neigh.second;

            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                minDistPQ.push({dist[v], v});
            }
        }
    }

    return {dist, parent};
}

void restorePath(int v, vector<int>& parent) {
    stack<int> path;
    for (int p=v; p != -1; p=parent[p]) {
        path.push(p);
    }
    while (!path.empty()) {
        cout << path.top() << " ";
        path.pop(); 
    }
    cout << endl;
}

int main() { 
    int n, m;
    cin >> n >> m;
    
    int u, v, w;
    vector<vector<pii>> adj(n);

    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        // adj[v].push_back({u, w});
    }

    int src = 0;

    pair<vector<int>, vector<int>> res = dijkstra(src, adj);

    vector<int> dists = res.first;
    vector<int> parents = res.second;

    for (int& x: dists) {
        cout << x << " ";
    }
    cout << endl;

    restorePath(5, parents);

    return 0; 
}