#include <iostream>
#include <vector>

using namespace std;

class DSU {
private:
    vector<int> parent;
public:
    DSU(int n) { // n - number of vertices
        parent.resize(n);

        for (int i=0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int v) {
        if (parent[v] == v)
            return v;
        return parent[v] = find(parent[v]); // path compression
    }

    void unite(int a, int b) {
        a = find(a); // root of a contains
        b = find(b); // root of b contains

        if (a != b) {
            parent[b] = a;
        }
    }

    void print() {
        for (int& x: parent) {
            cout << x << " ";
        }
        cout << endl;
    }
};

int main() { 

    int V = 4;

    DSU dsu(V);
    
    dsu.print();

    dsu.unite(0, 1);
    dsu.unite(2, 3);

    dsu.print();
    
    if (dsu.find(1) == dsu.find(3)) {
        cout << "cycle detected!\n";
    } else {
        cout << "not cycle\n";
    }
    dsu.unite(0, 3);
    dsu.print();
    if (dsu.find(0) == dsu.find(3)) {
        cout << "cycle detected!\n";
    } else {
        cout << "not cycle\n";
    }
    dsu.print();

    return 0; 
}