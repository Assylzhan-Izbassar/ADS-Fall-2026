#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define INF 100000000
typedef pair<int, int> pii;
typedef pair<vector<int>, vector<int>> pvv;

pvv dijsktra(int V, int src, vector<vector<pii>>& adj) {
    vector<int> dist(V, INF);
    priority_queue<pii, vector<pii>, greater<pii>> minDistPq;
    vector<int> parent(V, -1);

    dist[src] = 0;
    minDistPq.push({0, src});

    while (!minDistPq.empty()) {
        pii top = minDistPq.top();
        int d = top.first;
        int u = top.second;

        minDistPq.pop();

        if (d > dist[u]) continue;

        for (pii& neigh: adj[u]) {
            int v = neigh.first;
            int w = neigh.second;

            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                minDistPq.push({dist[v], v});
                parent[v] = u; 
            }
        }
    }

    return {dist, parent};
}

void restorePath(int v, vector<int>& parent) {
    stack<int> st;
    for (int i=v; i != -1; i=parent[i]) {
        st.push(i);
    }
    cout << "Path: "; 
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;
}

int main() { 
    int n, m;
    cin >> n >> m;

    vector<vector<pii>> adj(n);
    int u, v, w;
    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }
    int src = 0;
    pvv res = dijsktra(n, src, adj);
    vector<int> dist = res.first;
    vector<int> parent = res.second;

    for (int u=0; u < n; ++u) {
        cout << u << " ";
    }
    cout << endl;
    for (int& x: dist) {
        cout << x << " ";
    }
    cout << endl;

    restorePath(1, parent); 

    return 0; 
}