#include <iostream>
#include <vector>

using namespace std;

class DSU {
    vector<int> parent;
public:
    DSU(int V) { // V is # vertices
        parent.resize(V);

        for (int i=0; i < V; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) {
        // this method will return the root of set;
        if (parent[v] == v) {
            return v;
        }
        return find(parent[v]);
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
    int V = 4;
    
    DSU dsu(V);

    dsu.unite(0, 1);
    dsu.unite(2, 3);

    dsu.printState();

    dsu.unite(1, 3);
    dsu.printState();

    if (dsu.find(1) == dsu.find(2)) {
        cout << "FOUND CYCLE\n";
    } else {
        cout << "NOT FOUND\n";
    }

    return 0; 
}