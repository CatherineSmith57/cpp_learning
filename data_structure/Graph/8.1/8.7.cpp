#include <iostream>
#include <stack>
#include <vector>
#define INF 99999
using namespace std;

struct Graph{
    vector<vector<int>> AdjList;
    int V;
    void ini(int n){
        AdjList.resize(n+1);
        V = n;
    }
};

vector<bool> visited;

void input(Graph& g){
    int n;
    cin >> n;
    g.ini(n);
    visited.resize(n,0);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            bool f;
            cin >> f;
            if (f)
            {
                g.AdjList[i].push_back(j);
            }
            
        }
    }


    
}
int tt = 0;     // for counting
void dfs(Graph g, int v){
    cout << v << " ";
    tt++;
    for (int i : g.AdjList[v])
    {
        if (!visited[i] && tt < g.V)
        {
            visited[i] = 1;
            dfs(g,i);
            //visited[i] = 0;       // only once
        }
    }
}


void no_recursion (Graph g ,int v){
    stack<int> st;
    st.push(v);
    visited[v] = 1;
    cout << v << " ";
    while (!st.empty())
    {
        int u = st.top();
        bool found = 0;
        int new_f;
        for (int i : g.AdjList[u])
        {
            if (!visited[i])
            {
                st.push(i);
                found = 1;
                visited[i] = 1;
                new_f = i;
                tt++;
                break;
            }
        }
        if (!found)
        {
            st.pop();
        }
        else if (tt < g.V)
        {
            cout << new_f << " ";
        } 
    }
    cout << endl;
    
}

void recursion(Graph g,int v){
    visited[v] = 1;
    dfs(g,v);
}

int main(){
    Graph g;
    input(g);

    int v;
    cin >> v;

    if (g.V == 0)
    {
        cout << -1;
        return 1;
    }

    no_recursion(g,v);

    visited.assign(g.V, false);
    tt = 0;
    
    recursion(g,v);

    return 0;
}
