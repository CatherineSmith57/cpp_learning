#include <iostream>
using namespace std;

const int N = 20;
const int INF = 999999;

int graph[N][N];
int dista[N][N];
int n, m;

void Floyd() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dista[i][j] = graph[i][j];
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dista[i][k] < INF && dista[k][j] < INF &&
                    dista[i][k] + dista[k][j] < dista[i][j]) {
                    dista[i][j] = dista[i][k] + dista[k][j];
                }
            }
        }
    }
}

int main() {
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) graph[i][j] = 0;
            else graph[i][j] = INF;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u][v] = w;
    }

    Floyd();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dista[i][j] == INF) cout << "INF ";
            else cout << dista[i][j] << " ";
        }
        cout << "\n";
    }

    return 0;
}
