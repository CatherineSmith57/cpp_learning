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
    int n, m, s, t;
    cin >> n >> m >> s >> t;

    vector<vector<Edge>> graph(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
    }

    vector<long long> dist1(n + 1, INF);  // 到每个点的最短路
    vector<long long> dist2(n + 1, INF);  // 到每个点的次短路
    priority_queue<State> pq;

    dist1[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        long long d = cur.dist;
        int u = cur.u;

        // 比当前记录的次短路还差，就没有继续扩展的必要了
        if (d > dist2[u]) {
            continue;
        }

        for (const Edge& e : graph[u]) {
            int v = e.to;
            long long newDist = d + e.w;

            if (newDist < dist1[v]) {
                swap(newDist, dist1[v]);
                pq.push({dist1[v], v});
            }

            if (newDist > dist1[v] && newDist < dist2[v]) {
                dist2[v] = newDist;
                pq.push({dist2[v], v});
            }
        }
    }

    if (dist2[t] == INF) {
        cout << -1;
    } else {
        cout << dist2[t];
    }

    return 0;
}
