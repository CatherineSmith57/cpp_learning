#include <iostream> 
#include <vector>
#include <queue>
#include <algorithm>
#define INF 99999
using namespace std;

struct AOEN{
    int V;
    int E;
    vector<vector<int>> AdjMtx;
    int S;
    int T;
    vector<int> ve;
    vector<int> vl;
    vector<int> in_degree;
    vector<int> out_degree;
    AOEN(int n,int m):V(n),E(m){
        AdjMtx.resize(n+1,vector<int>(n+1));
        AdjMtx.assign(n+1,vector<int>(n+1,0));
        ve.resize(n+1,0);
        vl.resize(n+1,INF);
        in_degree.resize(n+1,0);
        out_degree.resize(n+1,0);
        }
};

vector<int> visited;        // 0 1 2 three states!

AOEN input(){
    int n,m;
    cin >> n >> m;
    AOEN g(n,m);
    
    visited.assign(n+1,0);
    for (int i = 0; i < m; i++)
    {
        int u,v,w;
        cin >> u >> v >> w;
        g.AdjMtx[u][v] = w;
        g.out_degree[u]++;
        g.in_degree[v]++;
    }
    
    for (int i = 1; i <= n; i++)
    {
        if (g.in_degree[i] == 0)
        {
            g.S = i;
        }
        if (g.out_degree[i] == 0)
        {
            g.T = i;
        }
    }
    return g;
}


void topoSort(AOEN &g){
    queue<int> q;
    int V = g.V;
    for (int i = 1; i <= V; i++)
    {
        if (g.in_degree[i] == 0)
        {
            q.push(i);
        }
        
    }
    vector<int> path;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        path.push_back(u);
        
        for(int i = 1; i <= V;i++)
        {
            if(g.AdjMtx[u][i]){
                g.in_degree[i]--;
                g.ve[i] = max(g.ve[i] ,g.ve[u] + g.AdjMtx[u][i]);
                
                if (g.in_degree[i] == 0)
                {
                    q.push(i);
                }
            }
        }
            //cout << g.ve[u];
        // for (int i : g.AdjMtx[u])
        // {
        //     g.in_degree[i]--;
        //     g.ve[i] = max(g.ve[i] ,g.ve[u] + g.AdjMtx[u][i]);
        //     if (g.in_degree[i] == 0)
        //     {
        //         q.push(i);
        //     }
        // }
    }
    // for (int i : path)
    // {
    //     cout << i << " ";
    // }
    
}

int main(){
    AOEN g = input();

    topoSort(g);
    //bfs(g);
    //cout << g.T;
    if (g.ve[g.T] < INF)  
        cout << g.ve[g.T];
    else cout << "IMPOSSIBLE";
}


