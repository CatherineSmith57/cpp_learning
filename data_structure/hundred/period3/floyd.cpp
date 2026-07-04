/*Floyd算法-多源最短路径
一、问题描述
给定一个带权有向图，使用Floyd算法求任意两点之间的最短路径长度。

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 200, 1 ≤ m ≤ 10000），表示节点数和边数。
接下来m行，每行三个整数u、v、w，表示从u到v有一条权重为w的有向边。

三、输出形式
输出n行n列的矩阵，第i行第j列表示从节点i到节点j的最短路径长度。如果无法到达，输出"INF"。

四、样例输入

4 4
1 2 1
2 3 2
1 3 5
3 4 1
五、样例输出

0 1 3 4
INF 0 2 3
INF INF 0 1
INF INF INF 0
六、样例说明
Floyd算法计算所有点对之间的最短距离。

七、评分标准
共10个测试用例。

八、类库使用要求
只能使用数组，必须实现Floyd算法。*/

#include <iostream>
using namespace std;

const int MAXN = 205;
const int INF = 1000000000;

int dista[MAXN][MAXN];

void initDist(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) {
                dista[i][j] = 0;
            } else {
                dista[i][j] = INF;
            }
        }
    }
}

void floyd(int n) {
    // TODO:
    // 1. 外层枚举中转点 k
    // 2. 中间枚举起点 i
    // 3. 内层枚举终点 j
    // 4. 如果 i -> k 和 k -> j 都可达，就尝试更新 i -> j
    //
    // 提示：
    // if (dista[i][k] < INF && dista[k][j] < INF) {
    //     dista[i][j] = min(dista[i][j], dista[i][k] + dista[k][j]);
    // }
}

void printAnswer(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j > 1) {
                cout << " ";
            }

            if (dista[i][j] >= INF) {
                cout << "INF";
            } else {
                cout << dista[i][j];
            }
        }
        cout << "\n";
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    initDist(n);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        // 如果同一条边出现多次，要保留较小边权
        if (w < dista[u][v]) {
            dista[u][v] = w;
        }
    }

    floyd(n);
    printAnswer(n);
    return 0;
}
