#include <iostream>
#include <vector>
using namespace std;

struct Btnode {
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char v): data(v), lchild(nullptr), rchild(nullptr) {}
};

Btnode* build(const vector<char>& level, const vector<char>& in, int l, int r) {
    if (level.empty() || l > r) return nullptr;

    char rootVal = level[0];
    Btnode* root = new Btnode(rootVal);

    int k = l;
    while (k <= r && in[k] != rootVal) ++k;

    vector<char> leftLevel, rightLevel;
    for (int i = 1; i < (int)level.size(); ++i) {
        bool inLeft = false;
        for (int j = l; j < k; ++j) {
            if (in[j] == level[i]) {
                inLeft = true;
                break;
            }
        }
        if (inLeft) leftLevel.push_back(level[i]);
        else rightLevel.push_back(level[i]);
    }

    root->lchild = build(leftLevel, in, l, k - 1);
    root->rchild = build(rightLevel, in, k + 1, r);
    return root;
}

void print_pre(Btnode* root) {
    if (!root) return;
    cout << root->data;
    if (root->lchild || root->rchild) cout << ' ';
    if (root->lchild) {
        print_pre(root->lchild);
        if (root->rchild) cout << ' ';
    }
    if (root->rchild) print_pre(root->rchild);
}

int main() {
    int n;
    bool firstCase = true;
    while (cin >> n) {
        vector<char> level(n), in(n);
        for (int i = 0; i < n; ++i) cin >> level[i];
        for (int i = 0; i < n; ++i) cin >> in[i];

        Btnode* root = build(level, in, 0, n - 1);
        if (!firstCase) cout << "\n\n";
        print_pre(root);
        firstCase = false;
    }
    return 0;
}