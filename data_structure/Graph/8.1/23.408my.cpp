#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#define maxV 256
using namespace std;

typedef struct{
    int numberVertices, numEdges;
    char VerticesList[maxV];           
    int edge[maxV][maxV];
} MGraph;

int in_degree[256] = {0};
int out_degree[256] = {0};

void ini(MGraph &g){
    g.numberVertices = 0;
    g.numEdges = 0;
    memset(g.VerticesList,0,sizeof(g.VerticesList));
    memset(g.edge,0,sizeof(g.edge));
}

void input(MGraph& g){
    string data;
    while (getline(cin,data))
    {
        if (data != "")
        {
            break;
        }
    }
    
    
    int j = 0;
    for (char c : data)
    {
        if (isalpha(c))
        {
            g.VerticesList[j++] = c;
            g.numberVertices++;
        }
    }
    while (getline(cin,data))
    {
        if (data != "")
        {
            break;
        }
    }    int len = data.length();
    for (int i = 0; i < len ;i++){
        char c = data[i];
        if (c == ')')
        {
            char u = data[i-3];
            char v = data[i-1];
            g.edge[u][v] = 1;
            g.numEdges++;
            out_degree[u]++;
            in_degree[v]++;
        }
        
    }
    
}
vector<char> Kvervex(MGraph& g){
    vector<char> res;
    for (int i = 0; i < g.numberVertices; i++)
    {
        char c = g.VerticesList[i];
        if (out_degree[c] > in_degree[c])
        {
            res.push_back(c);
        }
        
    }
    
    return res;
}
void print(vector<char> res){
    cout << "K vertices:";
    for (char c : res)
    {
        cout << " " << c;
    }
    cout << endl;
    cout << "Number of K vertices: " << res.size();
}
int main(){
    MGraph g;
    ini(g);
    input(g);
    vector<char> res = Kvervex(g);
    print(res);
    return 0;
}