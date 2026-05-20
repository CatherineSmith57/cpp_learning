#include <iostream>
#include <queue>
using namespace std;

struct Btnode {
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char c) : data(c), lchild(nullptr), rchild(nullptr) {}
};

Btnode* create_bt(int n) {
    if (n <= 0) return nullptr;

    char x, l, r;
    cin >> x >> l >> r;

    Btnode* root = new Btnode(x);
    queue<Btnode*> q;

    if (l != '#') {
        root->lchild = new Btnode(l);
        q.push(root->lchild);
    }
    if (r != '#') {
        root->rchild = new Btnode(r);
        q.push(root->rchild);
    }

    for (int i = 1; i < n; i++) {
        cin >> x >> l >> r;
        if (q.empty()) break;

        Btnode* cur = q.front();
        q.pop();
        cur->data = x;

        if (l != '#') {
            cur->lchild = new Btnode(l);
            q.push(cur->lchild);
        }
        if (r != '#') {
            cur->rchild = new Btnode(r);
            q.push(cur->rchild);
        }
    }

    return root;
}

int find_min_level(Btnode* root, char target) {
    if (!root) return 0;

    queue<Btnode*> q;
    q.push(root);
    int level = 1;

    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            Btnode* cur = q.front();
            q.pop();

            if (cur->data == target) return level;
            if (cur->lchild) q.push(cur->lchild);
            if (cur->rchild) q.push(cur->rchild);
        }
        level++;
    }

    return 0;
}

int main() {
    int n;
    cin >> n;

    Btnode* root = create_bt(n);

    char x;
    cin >> x;

    cout << find_min_level(root, x);
    return 0;
}