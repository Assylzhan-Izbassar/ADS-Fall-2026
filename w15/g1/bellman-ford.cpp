#include <iostream>
#include <vector>

using namespace std;

#define INF 1e9

class Edge {
public:
    int u, v, c;
};

vector<int> bellmanFord(int V, int src, vector<Edge>& edges) {
    vector<int> dist(V, INF);

    dist[src] = 0;

    for (int i=0; i < V; ++i) {
        for (Edge& edge: edges) {
            if (dist[edge.u] != INF && dist[edge.v] > dist[edge.u] + edge.c) {
                if (i == V - 1) return {-1};
                dist[edge.v] = dist[edge.u] + edge.c;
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
        edges.push_back({v, u, w});
    }

    vector<int> res = bellmanFord(n, 0, edges);

    for (int& x: res) {
        cout << x << " ";
    }
    cout << endl;

    return 0; 
}