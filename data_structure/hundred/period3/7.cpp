#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Edge{
    int u;
    int v;
    int w;

};
vector<int> parent;
int n,m;

bool cmp(const Edge &a,const Edge &b){
    return  a.w  < b.w;
}

int find(int x){
    if (parent[x] != x)
    {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

void unite(int a,int b){
    int fa = find(a);
    int fb = find(b);
    if (fa != fb)
    {
        parent[fb] = fa;
    }
    
}


int mst(vector<Edge> &edges,int skipID){
    int mstCnt = 0;
    int ecnt = 0;

    for (int i = 1; i <= n; i++)
    {
        parent[i] = i;
    }

    for (int i = 0;i < m;i++)
    {
        if(i == skipID) continue;
        int u = edges[i].u;
        int v = edges[i].v;
        if (find(u) != find(v))
        {
            unite(u,v);
            mstCnt += edges[i].w;
            ecnt++;
        }
        if (ecnt == n-1)
        {
            break;
        }
        
    }
    if (ecnt != n-1)
    {
        return -1;
    }
    
    return mstCnt;
}



int main(){
    cin >> n >> m;
    vector<Edge> edges(m);
    parent.reserve(n+1);
    for (int i = 1; i <= n; i++)
    {
        parent[i] = i;
    }
    
    for (int i = 0;i < m; i++)
    {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    
    sort(edges.begin(),edges.end(),cmp);

    int mstCnt = 0;
    int ecnt = 0;

    //mst_dfs(edges);


    for (Edge e : edges)        //先建立一颗mst
    {
        if (find(e.u) != find(e.v))
        {
            unite(e.u,e.v);
            mstCnt += e.w;
            ecnt++;
        }
        if (ecnt == n-1)
        {
            break;
        }
        
    }
    
    bool unique = true;

    for (int i = 0; i < n-1; i++)
    {
        int mst2 = mst(edges,i);
        if (mst2 == mstCnt)
        {
            unique = false;
            break;
        }
        
    }
    if (unique)
    {
        cout << "YES " << mstCnt;
    }
    else cout << "NO " <<  mstCnt;

}

/*判断最小生成树唯一性
一、问题描述
给定一个带权无向连通图，判断其最小生成树（MST）是否唯一。如果唯一，输出"YES"和MST的总权重；如果不唯一，输出"NO"和最小MST的总权重。

二、输入形式
第一行输入两个正整数n和m（1 ≤ n ≤ 100, 1 ≤ m ≤ 1000），表示节点数和边数。
接下来m行，每行三个整数u、v、w，表示节点u和v之间有一条权重为w的边。

三、输出形式
如果MST唯一，输出"YES"和总权重，空格分隔。
如果MST不唯一，输出"NO"和最小总权重，空格分隔。

四、样例输入1

4 5
1 2 1
1 3 4
2 3 2
2 4 5
3 4 3
五、样例输出1

YES 6
六、样例输入2

4 5
1 2 1
1 3 1
2 3 1
2 4 1
3 4 1
七、样例输出2

NO 3
八、样例说明
样例1：MST包含边(1,2,1), (2,3,2), (3,4,3)，唯一。
样例2：所有边权重都是1，存在多个MST，总权重都是3。

九、评分标准
共10个测试用例。

十、类库使用要求
可以使用vector、algorithm。使用并查集。*/