#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <limits>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int x) : data(x), lchild(nullptr), rchild(nullptr) {}
};

Btnode* create_bt(int n)
{
    Btnode* root = nullptr;
    int cnt = 0;
    queue<Btnode*> q;
    int x;
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        Btnode* new_node;
        if (x == -1)
            new_node = nullptr;
        else
            new_node = new Btnode(x);

        q.push(new_node);

        if (i == 0)
        {
            root = new_node;
            continue;
        }

        Btnode* cur = q.front();
        // 如果当前父结点为空，跳过
        while (cur == nullptr)
        {
            q.pop();
            cur = q.front();
        }

        if (cnt == 0)
        {
            cur->lchild = new_node;
            cnt = 1;
        }
        else // cnt == 1
        {
            cur->rchild = new_node;
            cnt = 0;
            q.pop();
        }
    }
    return root;
}

int findk(Btnode* root, int k)
{
    int ans = -1;
    Btnode* cur = root;
    while (cur)
    {
        if (cur->data > k)
        {
            ans = cur->data;   
            cur = cur->lchild; 
        }
        else
        {
            cur = cur->rchild; // 当前结点 <= k，往右找更大的
        }
    }
    return ans;
}

int main()
{
    int n;
    cin >> n;
    Btnode* root = create_bt(n);
    int k;
    cin >> k;
    cout << findk(root, k) << endl;
    return 0;
}
