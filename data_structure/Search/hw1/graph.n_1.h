#include <iostream> 
#include <vector>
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