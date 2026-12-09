#include <iostream>
#include <vector>

using namespace std;

void floydWarshall(int V, vector<vector<int>>& dist) {
    for (int k=0; k < V; ++k) {
        for (int i=0; i < V; ++i) {
            for (int j=0; j < V; ++j) {
                if (dist[i][k] != INT32_MAX && dist[k][j] != INT32_MAX) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
}

int main() {
    vector<vector<int>> dist = {
        {0, 4, 2, INT32_MAX, INT32_MAX, INT32_MAX},
        {INT32_MAX, 0, 5, 10, INT32_MAX, INT32_MAX},
        {INT32_MAX, INT32_MAX, 0, INT32_MAX, 3, INT32_MAX},
        {INT32_MAX, INT32_MAX, INT32_MAX, 0, INT32_MAX, 11},
        {INT32_MAX, INT32_MAX, INT32_MAX, 4, 0, INT32_MAX},
        {INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, 0},
    };
    int V = 6;
    floydWarshall(V, dist);

    for (int i=0; i < V; ++i) {
        for (int j=0; j < V; ++j) {
            cout << dist[i][j] << " ";
        }
        cout << endl;
    }

    return 0; 
}