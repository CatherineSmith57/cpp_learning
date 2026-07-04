#include <iostream>
using namespace std;

const int N = 105;
const int INF = 1000000000;

int n, m;
int graph[N][N];
int dista[N][N];

void Floyd() {
    // 1. 先把原图复制到 dista
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            dista[i][j] = graph[i][j];
        }
    }

    // 2. 核心算法留给你自己补
    // 提示 1：最外层一定是 k，表示“允许前 1~k 个点作为中转点”
    // 提示 2：想一想，i 到 j 经过 k 会不会更短
    // 提示 3：更新前要先判断 dista[i][k] 和 dista[k][j] 不是 INF
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                // TODO:
                // if (_______________________________) {
                //     dista[i][j] = __________________;
                // }

                if (dista[i][k] != INF && dista[k][j] != INF && dista[i][j] > dista[i][k] + dista[k][j])
                {
                    dista[i][j] = dista[i][k] + dista[k][j];
                }
                
            }
        }
    }
}

int main() {
    cin >> n >> m;

    // 初始化邻接矩阵
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                graph[i][j] = 0;
            } else {
                graph[i][j] = INF;
            }
        }
    }

    // 输入 m 条边
    // 如果题目是无向图，就把反向边也赋值
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < graph[u][v]) {
            graph[u][v] = w;
            // graph[v][u] = w;  // 无向图时打开这一句
        }
    }

    Floyd();

    // 输出任意两点最短路矩阵
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dista[i][j] == INF) {
                cout << "INF ";
            } else {
                cout << dista[i][j] << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}
