#include <iostream>
#include <vector>
#include <string>
#define INF 99999
using namespace std;

struct graph
{
    int size;
    vector<vector<int>> edges;
    graph(int n):size(n){
        edges.resize(n+1,vector<int>(n+1));
        for (int i = 1; i <= size; i++)
            for (int j = 1; j <= size; j++)
            {
                edges[i][j] = INF;
            }
        
    }
};


void Prim(graph g,int start){
    int n = g.size;
    vector<int> min_w(n+1,INF);
    vector<int> parent(n+1,-1);
    vector<bool> in_mst(n+1,false);
    for (int i = 1; i <= n; i++)
    {
        parent[i] = i;
    }
    min_w[start] = 0;
    parent[start] = -1;
    for (int i = 1; i <= n; i++)
    {
        int min_weight = INF;
        int u = -1;
        for (int j = 1; j <= n; j++)
        {
            if(!in_mst[j] && min_w[j] < min_weight){
                u = j;
                min_weight = min_w[j];
            }
        }

        if (u == -1)
        {
            cout << "Impossible\n";
            return;
        }
        
        in_mst[u] = 1;

        for (int j = 1; j <= n; j++)
        {
            if (!in_mst[j] && g.edges[u][j] < min_w[j])
            {
                //cout << g.edges[u][j] << endl;
                min_w[j] = min(g.edges[u][j],min_w[j]);
                parent[j] = u;
            }
            
        }
        

    }
    for (int i = 1; i <= n; i++)
    {
        cout << i << " : " << parent[i] <<endl;
    }
    
}

int main(){
    int n,m;
    cin >> n >> m;
    graph g(n);

    for (int i = 0; i < m; i++)
    {
        int u,v,w;
        cin >> u >> v >> w;
        g.edges[u][v] = w;
        g.edges[v][u] = w;
    }
    int start;
    cin >> start;
    Prim(g,start);

}

/*
4 4
1 2 1
1 3 1
2 3 5
3 4 1
*/


/*Prim算法-最小生成树
一、问题描述
给定一个带权无向连通图，使用Prim算法求最小生成树（MST）的总权重。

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
可以使用vector、priority_queue。使用堆优化的Prim算法。*/