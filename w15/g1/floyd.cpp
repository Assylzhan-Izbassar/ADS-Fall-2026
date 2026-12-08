#include <iostream>
#include <vector>

using namespace std;

#define INF 1e9

vector<vector<int>> floydWarshall(int V, vector<vector<int>>& graph) {
    vector<vector<int>> dist(V, vector<int>(V));

    for (int k=0; k < V; ++k) {
        for (int i=0; i < V; ++i) {
            for (int j=0; j < V; ++j) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    return dist;
}

int main() { 
    int n;
    vector<vector<int>> graph(n, vector<int>(n));

    for (int i=0; i < n; ++i) {
        for (int j=0; j < n; ++j) {
            cin >> graph[i][j];
        }
    }
    
    //floydWarshall(n, graph);

    return 0; 
}