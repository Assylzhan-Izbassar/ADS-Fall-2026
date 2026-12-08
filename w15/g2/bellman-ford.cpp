#include <iostream>
#include <vector>

using namespace std;

#define INF 1e9

class Edge {
public:
    int u, v, w;
};

vector<int> bellmanFord(int V, int src, vector<Edge>& edges) {    
    vector<int> dist(V, INF);
    dist[src] = 0;

    for (int i=1; i <= V; ++i) {
        for (Edge& edge: edges) {
            if (dist[edge.u] != INF && dist[edge.v] > dist[edge.u] + edge.w) {
                if (i == V) return {-1}; // found negative cycle
                dist[edge.v] = dist[edge.u] + edge.w; 
            }
        }
    }
    return dist;
}

int main() { 

    int n, m;
    cin >> n >> m;
    
    int u, v, w;
    vector<Edge> edges;

    for (int i=0; i < m; ++i) {
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
        edges.push_back({v, u, w});
    }

    int src = 0;

    vector<int> res = bellmanFord(n, src, edges);

    // vector<int> dists = res.first;
    // vector<int> parents = res.second;

    for (int& x: res) {
        cout << x << " ";
    }
    cout << endl;

    return 0; 
}