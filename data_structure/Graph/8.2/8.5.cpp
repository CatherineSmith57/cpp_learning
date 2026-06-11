#include <iostream> 
#include <queue>
#include <vector>
using namespace std;

struct Graph
{
    vector<vector<int>> AdjList;
    int V;  // number 0 ~ n-1
    void ini(int n){
        V = n;
        AdjList.resize(n);
    }
};

void input_AdjL(Graph& g){
    int n;
    cin >> n;
    g.ini(n);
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
    
}

void bfs(int s,int e,Graph& g ){
    queue<int> q;
    bool f = 0;
    q.push(s);
    vector<bool> visited(g.V,0);
    while (!q.empty())
    {
        int cur = q.front(); q.pop();
        visited[cur] = 1;
        for (int i : g.AdjList[cur])
        {
            if (!visited[i])
            {
                visited[i] = 1;
                q.push(i);
            }
            if (i == e)
            {
                cout << "TRUE";
                f = 1;
            }
            
        }
        if (f)
        {
            break;
        }
        
    }
    if (!f)
    {
        cout << "FALSE";
    }
    
    
}

int main(){
    
    Graph g;
    input_AdjL(g);

    int s,e;
    cin >> s >> e;
    bfs(s,e,g);

}