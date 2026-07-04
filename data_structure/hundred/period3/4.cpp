#include <iostream>
#include <vector>
#include <queue>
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
void bfs(Graph& g,int start,vector<int>& path){
    queue<int> q;
    q.push(start);
    g.visited[start] = 1;
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        path.push_back(u);
        
        for (int i : g.AdjList[u])
        {
            if(!g.visited[i]) {
                q.push(i);
                g.visited[i] = 1;
            }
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
    bfs(g,start,path);
    printvec(path);
}