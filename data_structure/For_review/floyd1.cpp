#include <iostream>
#include <vector>
#define INF 99999
using namespace std;

vector<vector<int>> graph;
vector<vector<int>> dista;
int n,m;
void input(){
    
    cin >> n >> m;
    dista.assign(n+1,vector<int>(n+1,INF));
    graph.assign(n+1,vector<int>(n+1,INF));

    for (int i = 0; i < m; i++)
    {
        int u,v,w;
        cin >> u >> v >> w;
        graph[u][v] = w;    //有向图
        // graph[v][u] = w;
    }
    
    
}

void floyd(){
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
        {
            if (i == j)
            {
                graph[i][j] = 0;
                dista[i][j] = 0;
            }
            else if (graph[i][j] != INF)
            {
                dista[i][j] = graph[i][j];
            }
        }

    for (int k = 1; k <= n; k++)
    {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
            {
                if (dista[i][k] != INF && dista[k][j] != INF && dista[i][j] > dista[i][k] + dista[k][j])
                {
                    dista[i][j] = dista[i][k] + dista[k][j];
                }
                
            }
    }
    
    
}

int main(){
    input();
    floyd();

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dista[i][j] == INF) {
                cout << "INF ";
            } else {
                cout << dista[i][j] << " ";
            }
        }
        cout << "\n";
    }


}