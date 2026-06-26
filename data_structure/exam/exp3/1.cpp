#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 题目框架：
// 1. 读入村庄、道路、重建时间和查询
// 2. 根据“只允许已重建村庄通行”的规则处理每个询问
// 3. 具体最短路实现留给后续补充

static const int INF = 0x3f3f3f3f;

struct Edge {
    int to;
    int w;
};

struct Query {
    int x, y, t;
};

int N, M, Q;
vector<int> rebuildTime;
vector<vector<Edge>> graph;
vector<Query> queries;

void readInput() {
    cin >> N >> M;

    rebuildTime.resize(N);
    for (int i = 0; i < N; ++i) {
        cin >> rebuildTime[i];
    }

    graph.assign(N, {});
    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    cin >> Q;
    queries.resize(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> queries[i].x >> queries[i].y >> queries[i].t;
    }
}

// TODO: 如果你打算用 Floyd / Dijkstra / 分阶段最短路，
// 可以把初始化工作放在这里。
vector<int> dist;
vector<bool> visited;
void initSolver() {
    // 如果后面要做预处理，可以放这里
    dist.assign(N,INF);
    visited.assign(N,false);
}

// TODO: 根据第 t 天的“可通行村庄集合”计算 x 到 y 的最短路。
// 这里先返回 -1 作为占位。
int solveOneQuery(int x, int y, int t) {
    // 1. 起点和终点必须在第 t 天已经重建
    // 2. 只在“已重建村庄”组成的子图中求最短路
    // 3. 无法到达则返回 -1
    if (t < rebuildTime[x] || t < rebuildTime[y]) {
        return -1;
    }


    dist[x] = 0;

    for (int i = 0; i < N; i++)
    {
        int u = -1;
        int min_dist = INF;
        for (int j = 0;j < N;j++)     // ?
        {
            if (!visited[j] && dist[j] < min_dist && t >= rebuildTime[j])
            {
                min_dist = dist[j];
                u = j;
            }
            
        }
        if (u == -1) break;
        visited[u] = true;


        for (Edge e : graph[u])
        {
            if (!visited[e.to] && t >= rebuildTime[e.to] && dist[u] + e.w < dist[e.to])
            {
                dist[e.to] = dist[u] + e.w;
            }
        }
    }
    return dist[y] < INF ? dist[y] : -1;
}

void solve() {
    

    for (const auto &q : queries) {
        initSolver();
        cout << solveOneQuery(q.x, q.y, q.t) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    readInput();
    solve();
    return 0;
}
