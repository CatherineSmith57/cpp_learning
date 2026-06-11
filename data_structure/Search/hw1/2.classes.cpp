#include <iostream> 
#include <vector>
#include <queue>
using namespace std;

struct Graph{
    int V;
    int E;
    vector<vector <int>> AdjList;
    Graph(){}
    Graph(int v,int e):V(v),E(e){ AdjList.resize(v+1); }
};

vector<int> visited;        // 0 1 2 three states!

Graph input();

Graph input(){
    int n,m;
    cin >> n >> m;
    Graph g(n,m);
    visited.assign(n+1,0);
    for (int i = 0; i < m; i++)
    {
        int u,v;
        cin >> u >> v;
        g.AdjList[u].push_back(v);
    }
    return g;
}

static vector<int> path;

void dfs(Graph& g, int u){
    
    if (u < 0)
    {
        return ;
    }
    
    visited[u] = 1;

    for (int v : g.AdjList[u])
    {        
        if(!visited[v]){
            dfs(g,v);
            //path.push_back(v);
        }
        if (visited[v] == 1)
        {
            cout << "IMPOSSIBLE";
            //cout << -1;
            exit(0);
        }
        
    }
    path.push_back(u);  // post order
    visited[u] = 2;
}

void dfs_entry(Graph& g){
    for (int i = 0; i < g.V; i++)
    {
        if (!visited[i])
        {
            dfs(g,i);
        }
        
    }
    
}

int main(){
    Graph g = input();
    dfs_entry(g);   // post order
    //bfs_entry(g);
    int start = path.size()-1;
    for (int i : path)
    {
        cout << i << " ";
    }
    
}