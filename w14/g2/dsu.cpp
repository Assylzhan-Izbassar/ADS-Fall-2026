#include <iostream>
#include <vector>

using namespace std;

class DSU {
private:
    vector<int> parent;
public:
    DSU(int n) { // n is a # of vertices
        parent.resize(n);
        for (int i=0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) { // root
        while (parent[v] != v) {
            v = parent[v];
        }
        return v;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a != b) {
            parent[b] = a;
        }
    }

    void printState() {
        for (int& x: parent) {
            cout << x << " "; 
        }
        cout << endl;
    }
};

int main() { 

    int n = 4;
    DSU dsu(n);

    dsu.printState();

    dsu.unite(0, 3);
    dsu.unite(1, 2);

    dsu.printState();

    dsu.unite(3, 2);
    
    dsu.printState();

    return 0; 
}