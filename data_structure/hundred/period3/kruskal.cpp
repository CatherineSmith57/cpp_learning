/*Kruskal算法-最小生成树
一、问题描述
给定一个带权无向连通图，使用Kruskal算法求最小生成树（MST）的总权重。

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 1000, 1 ≤ m ≤ 100000），表示节点数和边数。
接下来m行，每行三个整数u、v、w，表示节点u和v之间有一条权重为w的边。

三、输出形式
输出一个整数，表示最小生成树的总权重。如果图不连通，输出-1。

四、样例输入

4 5
1 2 1
1 3 4
2 3 2
2 4 5
3 4 3
五、样例输出

6
六、样例说明
最小生成树包含边：(1,2,1), (2,3,2), (3,4,3)
总权重 = 1 + 2 + 3 = 6

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用vector、algorithm。必须实现并查集。*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;


struct Edge {
    int u, v, w;
};

vector<int> parent;

int find(int x) {
    // TODO
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

void unite(int a, int b) {
    // TODO
    
    int fa = find(a);
    int fb = find(b);

    if (fa != fb)
    {
        parent[fb] = fa;
    }
    
}

bool cmp(const Edge& a, const Edge& b) {
    // TODO
    return a.w < b.w;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end(), cmp);

    parent.resize(n + 1);
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    long long mstWeight = 0;
    int edgeCount = 0;

    for (const Edge& e : edges) {
        if (find(e.u) != find(e.v)) {
            // TODO: 合并
            unite(e.u,e.v);
            // TODO: mstWeight += ...
            mstWeight += e.w;
            // TODO: edgeCount++
            edgeCount++;
        }

        if (edgeCount == n - 1) {
            break;
        }
    }

    if (edgeCount != n - 1) {
        cout << -1;
    } else {
        cout << mstWeight;
    }
}