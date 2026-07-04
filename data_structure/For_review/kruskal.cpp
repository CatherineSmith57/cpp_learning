#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge
{
    int u;
    int v;
    int w;
    Edge(int uu,int vv,int ww):u(uu),v(vv),w(ww){}
};

vector<Edge> g;

bool cmp(const Edge& a,const Edge& b){
    return a.w < b.w;
}

vector<int> parent;

int  find(int x){
    if (parent[x] != x)
    {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

void Unite(int a,int b){
    int fa = find(a);
    int fb = find(b);
    if (fa != fb)
    {
        parent[fb] = fa;
    }
    
}

int main(){
    int n,m;
    cin >> n >> m;
    g.reserve(m);
    parent.resize(n+1,0);
    for (int i = 0; i < m; i++)
    {
        int u,v,w;
        cin >> u >> v >> w;
        g.push_back(Edge(u,v,w));
    }
    

    for (int i = 1; i <= n; i++)
    {
        parent[i] = i;
    }
    

    sort(g.begin(),g.end(),cmp);


    int mstWeight = 0;
    int cnt = 0;

    for (int i = 0; i < m; i++)
    {
        int a = g[i].u;
        int b = g[i].v;
        int fa = find(a);
        int fb = find(b);
        if (fa != fb)
        {
            Unite(a,b);
            mstWeight += g[i].w;
            cnt++;
        }
        if (cnt == n-1)
        {
            break;
        }
        
    }
    cout << mstWeight;
}