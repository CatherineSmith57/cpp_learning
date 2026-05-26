// 无向图 所以不用dijkstra


#include <iostream>
#include <vector>
#include <queue>
#define INF 99999
using namespace std;

vector<int> dist;
vector<int> maxroute;
struct Graph
{
    vector<vector<int>> AdjList;
    int V;
    void ini(int n){
        AdjList.resize(n+1);
        V = n;
    }
};

void bfs(const Graph& g , int v){
    queue<int> q;
    q.push(v);
    dist[v] = 0;            // initialize for vertex v
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        for (int i: g.AdjList[u])
        {
            if (dist[i] == INF)     // 第一次访问，有且仅有一次，保证路径最短
            {
                dist[i] = dist[u] + 1;
                q.push(i);
            }
        }
        
    }
    
}

void closest(const Graph& g , int v){
    bfs(g,v);
    int max = 0;
    for (int i = 0; i < g.V; i++)
    {
        if (dist[i] > max && dist[i] < INF)
        {
            max = dist[i];
            maxroute.clear();
            maxroute.push_back(i);
        }
        else if (dist[i] == max && i != v)
        {
            maxroute.push_back(i);
        }
    }
    if (maxroute.empty())
    {
        cout << -1;
        return ;
    }
    else{
        for (int i : maxroute)
        {
            cout << i << " ";
        }
    }
}

int main(){
    int n;
    cin >> n;
    Graph g;
    g.ini(n);
    dist.resize(n+1,INF);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int x ;
            cin >> x;
            if (x)
            {
                g.AdjList[i].push_back(j);   
            }
        }
    }
    int v;
    cin >> v;
    closest(g,v);
    return 0;
}

