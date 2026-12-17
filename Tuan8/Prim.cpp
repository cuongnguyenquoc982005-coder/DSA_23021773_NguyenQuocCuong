
#include <iostream>
using namespace std;

#define INF 999999

int main() {
    int n = 5;

    int graph[5][5] = {
        {0, 2, 3, INF, INF},
        {2, 0, 1, 4, INF},
        {3, 1, 0, 5, 6},
        {INF, 4, 5, 0, 2},
        {INF, INF, 6, 2, 0}
    };

    bool selected[5] = {false};

    // Bat dau tu dinh 0
    selected[0] = true;

    int total = 0;

    for (int k = 0; k < n - 1; k++) {

        int minWeight = INF;
        int u = -1, v = -1;

        // Tim canh nho nhat
        for (int i = 0; i < n; i++) {

            if (selected[i]) {

                for (int j = 0; j < n; j++) {

                    if (!selected[j] &&
                        graph[i][j] < minWeight) {

                        minWeight = graph[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        // Khong tim thay canh
        if (u == -1) {
            cout << "Do thi khong lien thong";
            return 0;
        }

        // Them dinh moi vao MST
        selected[v] = true;

        total += minWeight;

        cout << u << " - " << v
             << " : " << minWeight << endl;
    }

    cout << "Tong MST = " << total;

    return 0;
}

