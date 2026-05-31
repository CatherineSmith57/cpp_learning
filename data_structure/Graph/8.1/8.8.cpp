#include <iostream>
#include <vector>
using namespace std;

struct Graph {
    vector<vector<int>> AdjList;
    int V;
    void ini(int n) {
        AdjList.resize(n);
        V = n;
    }
};

vector<bool> visited;

void input(Graph& g) {
    int n;
    cin >> n;
    g.ini(n);
    visited.resize(n, false);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            bool f;
            cin >> f;
            if (f) {
                g.AdjList[i].push_back(j);
            }
        }
    }
}

// DFS to check if we can reach 'target' from 'u' without going through 'blocked'
bool dfs(Graph& g, int u, int target, int blocked) {
    if (u == target) return true;

    visited[u] = true;
    for (int w : g.AdjList[u]) {
        if (w == blocked) continue;
        if (!visited[w]) {
            if (dfs(g, w, target, blocked))
                return true;
        }
    }
    return false;
}

bool hasCycleThroughV(Graph& g, int v) {
    // For each pair of distinct neighbors of v
    for (int i = 0; i < g.AdjList[v].size(); i++) {
        for (int j = i + 1; j < g.AdjList[v].size(); j++) {
            int u = g.AdjList[v][i];
            int w = g.AdjList[v][j];

            // Check if u and w are connected without going through v
            visited.assign(g.V, false);
            visited[v] = true; // block v
            if (dfs(g, u, w, v)) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    Graph g;
    input(g);

    int v;
    cin >> v;

    if (hasCycleThroughV(g, v))
        cout << "TRUE" << endl;
    else
        cout << "FALSE" << endl;

    return 0;
}
