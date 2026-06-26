// done by ai

#include <iostream> 
#include <string>
#include <queue>
#include <stack>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct Node {
    long long val;
    Node *left, *right;
    Node(long long v) : val(v), left(nullptr), right(nullptr) {}
};

unordered_map<long long, Node*> mp;

Node* getNode(long long x) {
    if (mp.count(x)) return mp[x];
    mp[x] = new Node(x);
    return mp[x];
}

bool isNull(string s) {
    return s == "#";
}

bool isLeaf(Node* node) {
    return node && !node->left && !node->right;
}

void addLeft(Node* root, vector<long long>& res) {
    Node* cur = root->left;
    while (cur) {
        if (!isLeaf(cur)) res.push_back(cur->val);
        if (cur->left) cur = cur->left;
        else cur = cur->right;
    }
}

void addLeaves(Node* root, vector<long long>& res) {
    if (!root) return;
    if (isLeaf(root)) {
        res.push_back(root->val);
        return;
    }
    addLeaves(root->left, res);
    addLeaves(root->right, res);
}

void addRight(Node* root, vector<long long>& res) {
    vector<long long> tmp;
    Node* cur = root->right;
    while (cur) {
        if (!isLeaf(cur)) tmp.push_back(cur->val);
        if (cur->right) cur = cur->right;
        else cur = cur->left;
    }
    reverse(tmp.begin(), tmp.end());
    for (auto x : tmp) res.push_back(x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    string a, b, c;
    long long rootVal;

    cin >> a >> b >> c;
    rootVal = stoll(a);

    Node* root = getNode(rootVal);

    if (!isNull(b)) {
        root->left = getNode(stoll(b));
    }
    if (!isNull(c)) {
        root->right = getNode(stoll(c));
    }

    for (int i = 1; i < N; i++) {
        cin >> a >> b >> c;
        Node* parent = getNode(stoll(a));

        if (!isNull(b)) {
            parent->left = getNode(stoll(b));
        }
        if (!isNull(c)) {
            parent->right = getNode(stoll(c));
        }
    }

    vector<long long> ans;

    if (root) ans.push_back(root->val);

    addLeft(root, ans);
    addLeaves(root, ans);
    addRight(root, ans);

    for (int i = 0; i < ans.size(); i++) {
        if (i) cout << " ";
        cout << ans[i];
    }

    return 0;
}