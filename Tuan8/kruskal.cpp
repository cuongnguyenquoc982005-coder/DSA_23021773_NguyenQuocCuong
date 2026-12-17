
#include <iostream>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

int parent[100];

// Tim goc cua tap hop
int Find(int x) {
    if (parent[x] == x)
        return x;

    return parent[x] = Find(parent[x]);
}

// Gop hai tap hop
void Union(int u, int v) {
    int a = Find(u);
    int b = Find(v);

    parent[a] = b;
}

// So sanh trong so
bool compare(Edge a, Edge b) {
    return a.w < b.w;
}

int main() {
    int V = 5;
    int E = 7;

    Edge edges[7] = {
        {0, 1, 2},
        {0, 2, 3},
        {1, 2, 1},
        {1, 3, 4},
        {2, 3, 5},
        {2, 4, 6},
        {3, 4, 2}
    };

    // Khoi tao cac tap hop
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    // Sap xep canh tang dan
    sort(edges, edges + E, compare);

    int total = 0;
    int count = 0;

    cout << "Cac canh trong MST:\n";

    for (int i = 0; i < E; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        if (Find(u) != Find(v)) {
            Union(u, v);

            cout << u << " - " << v
                 << " : " << edges[i].w << endl;

            total += edges[i].w;
            count++;

            if (count == V - 1)
                break;
        }
    }

    if (count != V - 1) {
        cout << "Do thi khong lien thong";
    } else {
        cout << "Tong trong so MST = "
             << total;
    }

    return 0;
}

