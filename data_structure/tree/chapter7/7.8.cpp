#include <iostream>
#include <string>
#include <queue>
#include <sstream>
using namespace std;

struct Btnode{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* build_bt(int n){
    int x,l,r;
    Btnode* node[10001] = {nullptr};
    Btnode* root;
    for (int i = 0; i < n; i++)
    {
        cin >> x >> l >> r;
       
        
        if (!node[x])
        {
            Btnode* nn = new Btnode(x);
            node[x] = nn;
        }
        if (l && !node[l])
        {
            Btnode* nn = new Btnode(l);
            node[l] = nn;   
        }
        if (r && !node[r])
        {
            Btnode* nn = new Btnode(r);
            node[r] = nn;   
        }
        node[x]->lchild = node[l];
        node[x]->rchild = node[r];
        if (i == 0)
        {
            root = node[x];   
        }
    }
    return root;
}
int depth;
queue<Btnode*> q;
Btnode *last,*nlast;
int min_leaf(Btnode* root){
    if (!root || q.empty())
    {
        return 0;
    }
    Btnode* p;
    while (!q.empty())
    {
        p = q.front();
        if (!p->lchild && !p->rchild)
        {
            return depth;
        }
        if (p == last)
        {
            if (p->lchild)
            {
                q.push(p->lchild);
                nlast = p->lchild;
            }
            if (p->rchild )
            {
                q.push(p->rchild);
                nlast = p->rchild;
            }
            q.pop();
            last = nlast;
            depth++;
        }
        else {
            if (p->lchild)
            {
                q.push(p->lchild);
                nlast = p->lchild;
            }
            if (p->rchild )
            {
                q.push(p->rchild);
                nlast = p->rchild;
            }
            q.pop();
        }
        
        
    }
    
    return 0;
}

int main(){
    int n;
    cin >> n;
    Btnode* root = build_bt(n);
    last = root;
    q.push(root);
    cout << min_leaf(root);
}