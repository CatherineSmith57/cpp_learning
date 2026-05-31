#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> adj(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int x;
            cin >> x;
            if (x) adj[i].push_back(j);
        }
        sort(adj[i].begin(), adj[i].end());
        adj[i].erase(unique(adj[i].begin(), adj[i].end()), adj[i].end());
    }

    int v;
    cin >> v;

    vector<int> comp(n, -1);
    int compId = 0;
    queue<int> q;

    for (int s = 0; s < n; ++s) {
        if (s == v) continue;
        if (comp[s] != -1) continue;
        comp[s] = compId;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int w : adj[u]) {
                if (w == v) continue;
                if (comp[w] != -1) continue;
                comp[w] = compId;
                q.push(w);
            }
        }
        ++compId;
    }

    vector<int> seen(compId, 0);
    for (int a : adj[v]) {
        if (a == v) continue;
        int id = comp[a];
        if (id == -1) continue;
        if (seen[id]) {
            cout << "TRUE";
            return 0;
        }
        seen[id] = 1;
    }

    cout << "FALSE";
    return 0;
}
