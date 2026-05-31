#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Graph
{
    vector<vector<int>> AdjList;
    int numVertices;
    Graph(int n):AdjList(n, vector<int>()), numVertices(n){}
};
int visited[100000] = {0};
void input(Graph& g){
    for (int i = 0; i < g.numVertices; i++)
        for (int j = 0; j < g.numVertices; j++)
        {
            int p;
            cin >> p;
            if (p) g.AdjList[i].push_back(j);
        }

}

void bfs(Graph g, int u,int v){
    static int ip = 1;
    queue<int> q;
    q.push(u);
    while (!q.empty())
    {
        int cur = q.front(); q.pop();
        visited[cur] = ip;
        for(int i : g.AdjList[cur]){
            if(!visited[i] && i != v){
                visited[i] = ip;
                q.push(i);
            }
        }
    }
    ip++;
}

bool is_circle(Graph& g, int v){
    int size = g.numVertices;
    if ((int)g.AdjList[v].size() < 2) return false;

    for (int i = 0; i < size; i++)
    {
        if (!visited[i] && i != v)
        {
            bfs(g,i,v);
        }
    }

    vector<int> seen(size,0);
    for (int a : g.AdjList[v]) {
        if (a == v) continue;
        int cid = visited[a];
        seen[cid]++;
        if (seen[cid] > 1) return true;
    }
    return false;
}

int main(){
    int n;
    cin >> n;
    Graph g(n);
    input(g);
    int v;
    cin >> v;
    bool res = is_circle(g, v);
    if (res)
    {
        cout << "TRUE" << endl;
    }
    else{
        cout << "FALSE" << endl;
    }
    
    return 0;
}
