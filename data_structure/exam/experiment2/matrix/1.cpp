#include <fstream>
#include <vector>
using namespace std;

struct MNode {
    int row;
    int col;
    int data;
};

vector<MNode> fastTranspose(const vector<MNode>& M, int n) {
    vector<int> num(n, 0);
    for (const auto& e : M) {
        ++num[e.col];
    }

    vector<int> rowStart(n, 0);
    for (int col = 1; col < n; ++col) {
        rowStart[col] = rowStart[col - 1] + num[col - 1];
    }

    vector<MNode> T(M.size());
    for (const auto& e : M) {
        int pos = rowStart[e.col]++;
        T[pos] = {e.col, e.row, e.data};
    }
    return T;
}

int main() {
    ifstream fin("in.txt");
    ofstream fout("abc.out");
    if (!fin || !fout) return 0;

    int m, n, N;
    fin >> m >> n >> N;

    vector<MNode> M;
    // M.reserve(N);
    for (int i = 0; i < N; ++i) {
        int r, c, d;
        fin >> r >> c >> d;
        M.push_back({r, c, d});
    }

    vector<MNode> T = fastTranspose(M, n);

    fout << n << " " << m << " " << N << "\n";
    for (const auto& e : T) {
        fout << e.row << " " << e.col << " " << e.data << "\n";
    }
    return 0;
}
