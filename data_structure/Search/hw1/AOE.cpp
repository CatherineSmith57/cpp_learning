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
    vector<int> ve;
    vector<int> vl;
    vector<int> in_degree;
    vector<int> out_degree;
    AOEN(int n,int m):V(n),E(m){
        AdjMtx.resize(n+1,vector<int>(n+1));
        AdjMtx.assign(n+1,vector<int>(n+1,INF));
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
    
    return g;
}


int topoSort(AOEN &g){
    queue<int> q;
    int V = g.V;
    for (int i = 0; i < V; i++)
    {
        if (g.in_degree[i] == 0)
        {
            q.push(i);
        }
        
    }
    vector<int> path;
    int cnt = 0;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        path.push_back(u);
        cnt++;
        for(int i = 0; i < V;i++)
        {
            if(g.AdjMtx[u][i] != INF){
                g.in_degree[i]--;
                g.ve[i] = max(g.ve[i] ,g.ve[u] + g.AdjMtx[u][i]);
                //cout << g.ve[i] << " ";
                if (g.in_degree[i] == 0)
                {
                    q.push(i);
                    
                }
            }
        }

    }
    int maxLength = 0;
    for(int i = 0; i < V; i++){
        if(g.out_degree[i] == 0) 
            maxLength = max(maxLength, g.ve[i]);
    }
    
    if (cnt < V)
    {
        return -1;
    }
    return maxLength;
    
}

int main(){
    AOEN g = input();

    int f = topoSort(g);
    cout << f;
    //bfs(g);
    //cout << g.T;
    // if (f)  
    //     cout << g.ve[g.T];
    //else cout << -1;    // yes it is
}


