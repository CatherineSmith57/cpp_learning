#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<bool> visited;
struct Graph {
    vector<vector<int>> AdjList;
    size_t V;
    size_t E;
    void Space(int n){
        AdjList.resize(n+1);
    }
};

void BFS(const Graph& G,int start){
    queue<int> q;
    q.push(start);
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        visited[u] = true;
        for (int i : G.AdjList[u])
        {
            if (!visited[i])
            {
                q.push(i);
                visited[i] = true;
            }
        }
        
    }
    
}


int ConnectedComponent(const Graph& G){
    int cnt = 0;
    int end = G.V-1;
    for (int i = 0;i <= end; i++)
    {
        if (!visited[i])
        {
            BFS(G, i);
            cnt++;
        }
        
    }
    return cnt;
}

int main(){
    Graph G;
    // input
    cin >> G.V >> G.E;
    G.Space(G.V);
    visited.resize(G.V+1);
    for (size_t i = 0; i < G.E; i++)
    {
        int u,v;
        cin >> u >> v;
        G.AdjList[u].push_back(v);
        G.AdjList[v].push_back(u);
    }
    int cnt =  ConnectedComponent(G);
    cout << cnt;
}
