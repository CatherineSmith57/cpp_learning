#include "graph.n_1.h"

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