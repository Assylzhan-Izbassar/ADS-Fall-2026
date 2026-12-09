#include <iostream>
#include <vector>

using namespace std;

class Edge {
public:
    int u, v, w;
};

vector<int> bellmanFord(int V, int src, vector<Edge>& edges) {
    vector<int> dist(V, INT32_MAX);
    dist[src] = 0;

    for (int i=0; i < V; ++i) {
        for (Edge& edge: edges) {
            if (dist[edge.v] > dist[edge.u] + edge.w) {
                if (i == V-1) return {-1};
                dist[edge.v] = dist[edge.u] + edge.w;
            }
        }
    }
    return dist;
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
    int src = 0;
    vector<int> minDist = bellmanFord(n, src, edges);

    for (int& x: minDist) {
        cout << x << " ";
    }
    cout << endl;

    return 0; 
}