#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const long long INF = (1LL << 60);

struct Edge {
    int to;
    int w;
};

struct State {
    long long dist;
    int u;

    bool operator<(const State& other) const {
        return dist > other.dist;
    }
};

int main() {
    int n, m, s;
    cin >> n >> m >> s;

    vector<vector<Edge>> graph(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
    }

    vector<long long> dist(n + 1, INF);
    vector<bool> visited(n + 1, false);
    priority_queue<State> pq;

    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        int u = cur.u;
        if (visited[u]) {
            continue;
        }
        visited[u] = true;

        for (const Edge& e : graph[u]) {
            int v = e.to;
            long long newDist = dist[u] + e.w;

            if (!visited[v] && newDist < dist[v]) {
                dist[v] = newDist;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (i > 1) {
            cout << " ";
        }

        if (dist[i] == INF) {
            cout << -1;
        } else {
            cout << dist[i];
        }
    }

    return 0;
}
