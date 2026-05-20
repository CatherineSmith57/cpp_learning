#include <iostream>
using namespace std;

const int N = 20;
const int INF = 999999;

int graph[N][N];
int dista[N];
bool visited[N];
int parent[N];
int n, m;

void Dijkstra(int start) {
    for (int i = 0; i < n; i++) {
        dista[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dista[start] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        int min_dist = INF;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && dista[j] < min_dist) {
                min_dist = dista[j];
                u = j;
            }
        }

        if (u == -1) break;

        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] < INF && dista[u] + graph[u][v] < dista[v]) {
                dista[v] = dista[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }
}

int main() {
    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
           graph[i][j] = INF;
        }
        graph[i][i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u][v] = w;
        graph[v][u] = w;
    }

    int start;
    cin >> start;

    Dijkstra(start);

    for (int i = 0; i < n; i++) {
        cout << start << " -> " << i << " = ";
        if (dista[i] == INF) cout << "INF";
        else cout << dista[i];
        cout << "\n";
    }

    return 0;
}
