#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;
struct Node {
    char val;
    Node * ls, *rs;
    Node (char val) {
        this->val = val;
        ls = nullptr;
        rs = nullptr;
    }
};
struct btTree {
    Node * root;
    vector<char> order; //用来存储答案序列
    btTree (string s) {
        root = new Node (s[0]);
        queue <Node*> q;
        q.push(root);
        int idx = 0;
        while (!q.empty() && (int)idx < (int)(s.size() - 2)) {
            Node * cur = q.front();
            q.pop();
            if (s[++idx] != '#') {
                cur->ls = new Node (s[idx]);
                q.push (cur->ls);
            }
            if (s[++idx] != '#') {
                cur->rs = new Node (s[idx]);
                q.push (cur->rs);
            }
        }
        Slove();
    }
    void Recursion (Node * cur) {//递归函数体，如果需要的话
        //  HERE
        if (!cur)
        {
            return;
        }
        order.push_back(cur->val);
        Recursion(cur->rs);
        Recursion(cur->ls);

        
    }
    void Slove() {
        //  HERE
        Recursion(root);
        
        
    }
};

int main () {
    string s; cin >> s;
    btTree b(s);
    for (auto c: b.order) cout << c; 
}