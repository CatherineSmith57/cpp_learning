#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Graph {
    int V;
    int E;
    vector<vector<int>> adj;

    void init(int n) {
        V = n;
        adj.resize(V + 1);
    }
};

void BFS(const Graph& G, int start, vector<bool>& visited) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : G.adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

int ConnectedComponent(const Graph& G) {
    vector<bool> visited(G.V + 1, false);
    int cnt = 0;

    for (int i = 1; i <= G.V; i++) {
        if (!visited[i]) {
            BFS(G, i, visited);
            cnt++;
        }
    }

    return cnt;
}

int main() {
    Graph G;
    cin >> G.V >> G.E;
    G.init(G.V);

    for (int i = 0; i < G.E; i++) {
        int u, v;
        cin >> u >> v;
        G.adj[u].push_back(v);
        G.adj[v].push_back(u);
    }

    cout << ConnectedComponent(G);
    return 0;
}
