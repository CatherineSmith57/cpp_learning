#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

using namespace std;

int main() {

    int V, E;
    cin >> V >> E;
    int S, T;
    cin >> S >> T;

    vector<vector<int>> adj(V + 1);
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }


    vector<int> path;
    vector<bool> inPath(V + 1, false);
    bool found = false;

    function<void(int)> dfs = [&](int u) {
        if (u == T) {
            int end = path.size();
            for (int i = 0; i < end; i++) {
                if (i) cout << ' ';
                cout << path[i];
            }
            cout << '\n';
            found = true;
            return;
        }

        for (int v : adj[u]) {
            if (inPath[v]) continue;
            inPath[v] = true;
            path.push_back(v);
            dfs(v);
            path.pop_back();
            inPath[v] = false;
        }
    };

    inPath[S] = true;
    path.push_back(S);
    dfs(S);

    if (!found) cout << "No Path";
    return 0;
}
