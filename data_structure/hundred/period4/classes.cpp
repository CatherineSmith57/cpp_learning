/*18. 课程表-拓扑排序
课程表-拓扑排序
一、问题描述
你这个学期必须选修numCourses门课程，记为0到numCourses-1。在选修某些课程之前需要一些先修课程。先修课程按数组prerequisites给出，其中prerequisites[i] = [a, b]表示如果要学习课程a则必须先学习课程b。

请判断是否可能完成所有课程的学习？如果可以，输出一种可行的修课顺序。

二、输入形式
第一行输入两个整数numCourses和m（1 ≤ numCourses ≤ 2000, 0 ≤ m ≤ 5000），表示课程数量和先修课程数量。
接下来m行，每行两个整数a b，表示课程a的先修课程是b。

三、输出形式
如果无法完成所有课程，输出"IMPOSSIBLE"。
如果可以，输出一行numCourses个整数，表示一种可行的修课顺序。

四、样例输入

4 4
1 0
2 0
3 1
3 2
五、样例输出

0 1 2 3
六、样例说明
课程依赖关系：

课程1依赖课程0

课程2依赖课程0

课程3依赖课程1和2

一种可行的顺序：0 → 1 → 2 → 3

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用vector、queue。使用拓扑排序。*/

#include <iostream> 
#include <vector>
#include <queue>
using namespace std;

struct Graph{
    int V;
    int E;
    vector<vector <int>> AdjList;
    Graph(){}
    Graph(int v,int e):V(v),E(e){ AdjList.resize(v+1); }
};

vector<int> visited;        // 0 1 2 three states!

Graph input();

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

static vector<int> path;

void dfs(Graph& g, int u){
    
    if (u < 0)
    {
        return ;
    }
    
    visited[u] = 1;

    for (int v : g.AdjList[u])
    {        
        if(!visited[v]){
            dfs(g,v);
            //path.push_back(v);
        }
        if (visited[v] == 1)
        {
            cout << "IMPOSSIBLE";
            //cout << -1;
            exit(0);
        }
        
    }
    path.push_back(u);  // post order
    visited[u] = 2;
}

void dfs_entry(Graph& g){
    for (int i = 0; i < g.V; i++)
    {
        if (!visited[i])
        {
            dfs(g,i);
        }
        
    }
    
}

int main(){
    Graph g = input();
    dfs_entry(g);   // post order
    //bfs_entry(g);
    int start = path.size()-1;
    for (int i : path)
    {
        cout << i << " ";
    }
    
}