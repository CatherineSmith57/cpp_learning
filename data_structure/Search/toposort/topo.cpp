#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

struct Graph{
    int V;
    int E;
    vector<vector<int>> Adjlist;
    Graph(int v,int e):V(v),E(e){Adjlist.resize(v,vector<int>());}
};

vector<int> visited;

Graph input(){        // 不能返回局部对象的引用，改成按值返回
    int e,v;
    cin >> v >> e;
    Graph g(v,e);
    visited.assign(v,0);
    for (int i = 0; i < e; i++)
    {
        int u,v;
        cin >> u >> v;
        g.Adjlist[u].push_back(v);
    }
    return g;
}

bool dfs(int start,Graph& g,vector<int>& res){
    visited[start] = 2;
    for (int i : g.Adjlist[start])
    {
        if (!visited[i])
        {
            bool f = dfs(i,g,res);
            if (!f)
            {
                return 0;
            }
            
        }
        else if (visited[i] == 2)
        {
            return 0;
        }
        
        
    }
    visited[start] = 1;
    res.push_back(start);
    return 1;
}
void topoSort(Graph& g,vector<int>& res){
    for (int i = 0; i < g.V; i++)
    {
        if (!visited[i])
        {
            bool f = dfs(i,g,res);
            if (!f)
            {
                res.clear();
                return;
            }
            
        }
    }
    reverse(res.begin(),res.end());
    
}
void printvec(vector<int>& path){
    if (path.empty())
    {
        //cout << "Impossible";
        cout << -1;
        return ;
    }
    
    for (int i : path)
    {
        cout << i  << " ";
    }
    cout << "\n";
}
int main(){
    Graph g = input();
    vector<int> res;
    topoSort(g,res);
    printvec(res);
}
