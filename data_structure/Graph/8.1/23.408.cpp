#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <cctype>
#define maxV 256
using namespace std;

typedef struct {
    int numberVertices, numEgges;
    char VerticesList[maxV];
    int edge[maxV][maxV];
} MGraph;

static string trim(const string& s) {
    size_t l = 0;
    while (l < s.size() && isspace(static_cast<unsigned char>(s[l]))) l++;
    size_t r = s.size();
    while (r > l && isspace(static_cast<unsigned char>(s[r - 1]))) r--;
    return s.substr(l, r - l);
}

static vector<char> parseVerticesLine(const string& line) {
    vector<char> vertices;
    for (size_t i = 0; i < line.size(); i++) {
        if (isalpha(static_cast<unsigned char>(line[i]))) {
            vertices.push_back(line[i]);
        }
    }
    return vertices;
}

static void parseEdgesLine(const string& line, const unordered_map<char, int>& idx, MGraph& G) {
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && line[i] != '(') i++;
        if (i >= line.size()) break;
        i++;

        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) i++;
        if (i >= line.size()) break;
        char from = line[i];
        i++;

        while (i < line.size() && line[i] != ',') i++;
        if (i >= line.size()) break;
        i++;

        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) i++;
        if (i >= line.size()) break;
        char to = line[i];
        i++;

        while (i < line.size() && line[i] != ')') i++;
        if (i < line.size() && line[i] == ')') i++;

        auto itFrom = idx.find(from);
        auto itTo = idx.find(to);
        if (itFrom != idx.end() && itTo != idx.end()) {
            if (G.edge[itFrom->second][itTo->second] == 0) {
                G.edge[itFrom->second][itTo->second] = 1;
                G.numEgges++;
            }
        }
    }
}

int printVertices(MGraph G) {
    vector<int> inDeg(G.numberVertices, 0), outDeg(G.numberVertices, 0);
    for (int i = 0; i < G.numberVertices; i++) {
        for (int j = 0; j < G.numberVertices; j++) {
            if (G.edge[i][j] != 0) {
                outDeg[i] += 1;
                inDeg[j] += 1;
            }
        }
    }

    int cnt = 0;
    cout << "K vertices:";
    for (int i = 0; i < G.numberVertices; i++) {
        if (outDeg[i] > inDeg[i]) {
            cout << " " << G.VerticesList[i];
            cnt++;
        }
    }
    cout << "\n";
    cout << "Number of K vertices: " << cnt << "\n";
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string lineVertices, lineEdges;
    while (getline(cin, lineVertices)) {
        lineVertices = trim(lineVertices);
        if (!lineVertices.empty()) break;
    }
    while (getline(cin, lineEdges)) {
        lineEdges = trim(lineEdges);
        if (!lineEdges.empty()) break;
    }
    if (lineVertices.empty()) return 0;

    vector<char> vertices = parseVerticesLine(lineVertices);

    MGraph G{};
    G.numberVertices = static_cast<int>(vertices.size());
    G.numEgges = 0;
    for (int i = 0; i < maxV; i++) {
        G.VerticesList[i] = 0;
        for (int j = 0; j < maxV; j++) G.edge[i][j] = 0;
    }
    for (int i = 0; i < G.numberVertices; i++) G.VerticesList[i] = vertices[i];

    unordered_map<char, int> idx;
    idx.reserve(vertices.size() * 2 + 1);
    for (int i = 0; i < G.numberVertices; i++) idx[vertices[i]] = i;

    if (!lineEdges.empty()) parseEdgesLine(lineEdges, idx, G);

    printVertices(G);
    return 0;
}
