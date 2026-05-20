#include <iostream>
#define N 20
#define INF 999
using namespace std;
int graph[N][N];   
int n,m;
bool inMST[N];
int min_w[N];         //min_w[i] = i's min weight,when i is not in the MST
int parent[N];      //parent[i] = i's dad

void Prim(int start){
    // Initialize
    for (int i = 0; i < n; i++)
    {
        min_w[i] = INF;      // ok
        inMST[i] = false;
        parent[i] = -1;
    }

    min_w[start] = 0;     // start vertex is put in
    parent[start] = -1;
    for (int i = 0; i < n; i++)
    {
        int u = -1;
        int min_wei = INF;
        for (int j = 0; j < n; j++)
        {
            if (!inMST[j] && min_w[j] < min_wei)
            {
                min_wei = min_w[j];
                u = j;
            }
            
        }
        inMST[u] = true;

        for (int v = 0; v < n; v++)         //which has memery of former nodes
        {
            if (!inMST[v] && graph[u][v] < min_w[v])
            {
                min_w[v] = graph[u][v];
                parent[v] = u;
            }
            
        }
        
    }
    

    for (int i = 0; i < n; i++)
    {
        if (parent[i] != -1)
        {
            cout << parent[i] << " - " << i << " : " << graph[i][parent[i]] << endl;
        }
        
    }
    
}

int main(){
    cin >> n >> m;
    int start;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            graph[i][j] = INF;
        }
        graph[i][i] = 0;
    }
    
    for (int i = 0; i < m; i++)
    {
        int u,v,w;
        cin >> u >> v >> w;
        if (i == 0)
        {
            start = u;
        }
        graph[u][v] = w;
        graph[v][u] = w;
    }
    Prim(start);
    return 0;
}