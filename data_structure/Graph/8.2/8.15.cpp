// Dijkstra

#include <iostream>
#include <vector>
#define INFINITY 99999
using namespace std;



struct Graph
{
    
    int V;
    int E;
    vector<vector<int>> way;
    Graph(){}
    Graph(int v,int e):V(v),E(e){ way.resize(v+1,vector<int>(v+1)); }
};

vector<int> dist;
vector<bool> visited;

void dijkstra(int s,Graph& g ){
    int V = g.V;
    dist.assign(V+1,INFINITY);
    visited.assign(V+1,false);
    dist[s] = 0;
    for (int i = 1; i <= V; i++)
    {
        int u = -1;
        int min_dist = INFINITY;
        for (int j = 1;j <= V; j++)
        {
            if (!visited[j] && dist[j] < min_dist)
            {
                min_dist = dist[j];
                
                u = j;
            }
        }
        if (u == -1) break;

        visited[u] = true;
            for (int v = 1; v <= V; v++)
            {
                if (!visited[v] && dist[v] > dist[u] + g.way[u][v])
                {
                    dist[v] = dist[u]+g.way[u][v];
                }
                
            }
    }
    
    
}

Graph input(){
    
    int n,m;
    cin >> n >> m;
    Graph g(n,m);
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            int w;
            cin >> w;
            g.way[i][j] = (w == 0 ? INFINITY : w);
        }
        
    }
    return g;
}

int main(){
    Graph g = input();
    int s,t;
    cin >> s >> t;
    dijkstra(s,g);
    cout << (dist[t] == INFINITY ? -1 : dist[t]);
}