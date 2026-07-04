#include <iostream>
#include <vector>
using namespace std;

struct Graph
{
    int V;
    int E;
    vector<vector<int>> AdjList;
    vector<bool> visited;
    Graph(){}
    Graph(int v,int e):V(v),E(e){
        AdjList.resize(v+1,vector<int>());
        visited.resize(v+1,false);
    }
};



Graph input(){
    int m,n;
    cin >> n >> m;
    Graph g(n,m);
    for (int i = 0; i < m; i++)
    {
        int u,v;
        cin >> u >> v;
        g.AdjList[u].push_back(v);
        g.AdjList[v].push_back(u);
    }
    return g;   
}

void dfs(Graph& g,int start,vector<int>& path){
    g.visited[start] = 1;
    path.push_back(start);
    for (int u : g.AdjList[start])
    {
        if (!g.visited[u])
        {
            dfs(g,u,path);
        }
        
    }
    
}

void dfs_entry(Graph& g,int start,vector<int>& path){
    int v = g.V;
    dfs(g,start,path);
    for (int vrtx = 1; vrtx <= v; vrtx++)
    {
        if (!g.visited[vrtx])
        {
            dfs(g,vrtx,path);
        }
        
    }
    
}
void printvec(vector<int>& path){
    for (int i : path)
    {
        cout << i  << " ";
    }
    
}
int main(){
    Graph g = input();
    int start;
    cin >> start;
    vector<int> path;
    dfs_entry(g,start,path);
    printvec(path);
}