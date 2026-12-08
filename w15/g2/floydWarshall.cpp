// TODO: Find the bug here and resolve.
#include <iostream>
#include <vector>

using namespace std;

#define INF 10000000

vector<vector<int>> floydWarshall(vector<vector<int>>& graph) {
    int V = graph.size();
    vector<vector<int>> dist(V, vector<int>(V, INF));

    for (int k=0; k < V; ++k) {
        for (int i=0; i < V; ++i) {
            for (int j=0; j < V; ++j) {
                if (graph[i][k] != INF && graph[k][j] != INF) 
                    dist[i][j] = min(dist[i][j], graph[i][k] + graph[k][j]);
            }
        }
    }
    return dist;
}

int main() {
    int n = 6;
    vector<vector<int>> graph = {
        {0, 4, 2, INF, INF, INF},
        {INF, 0, 5, 10, INF, INF},
        {INF, INF, 0, INF, 3, INF},
        {INF, INF, INF, 0, INF, 11},
        {INF, INF, INF, 4, 0, INF},
        {INF, INF, INF, INF, INF, 0},
    };

    vector<vector<int>> res = floydWarshall(graph);

    for (int i=0; i < n; ++i) {
        for (int j=0; j < n; ++j) {
            cout << res[i][j] << " "; 
        }
        cout << endl;
    }

    return 0; 
}