#include <iostream>
#include <queue>
using namespace std;
struct Btnode {
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char v): data(v), lchild(nullptr), rchild(nullptr) {}
};

Btnode* list[256] = {nullptr};
int n;

Btnode* create_bt(){
    cin >> n;
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        char x,l,r;
        cin >> x >> l >> r;      
        if (!list[x])
        {
            Btnode* nn = new Btnode(x);
            list[x] = nn;
        }
        if (l != '#' && !list[l])
        {
            Btnode* nn = new Btnode(l);
            list[l] = nn;
        }
        if (r != '#' && !list[r])
        {
            Btnode* nn = new Btnode(r);
            list[r] = nn;
        }
        if (i == 0)
        {
            root = list[x];
        }
        list[x]->lchild = list[l];
        list[x]->rchild = list[r];
    }
    if (root)
    {
        return root;
    }
    else return nullptr;
    
}

bool is_leaf(Btnode* root){
    return !root->lchild && !root->rchild;
}

bool is_cptbt(Btnode* root){
    if (!root)
    {
        return 1;
    }
    
    queue<Btnode*> q;
    q.push(root);
    bool flag = 0;
    Btnode *last = root, *nlast = nullptr;
    while (!q.empty())
    {
        root = q.front(); q.pop();
        
        if (flag && !is_leaf(root))
        {
            return 0;
        }
        if (!root->lchild && root->rchild)
        {
            return 0;
        }
        
        if (last && last == root)
        { 
            if (root->lchild)
            {
                q.push(root->lchild);
                nlast = root->lchild;
            }
            if (root->rchild)
            {
                q.push(root->rchild);
                nlast = root->rchild;
            }
            last = nlast;
        }
        else{
            if (root->lchild)
            {
                q.push(root->lchild);
                nlast = root->lchild;
            }
            if (root->rchild)
            {
                q.push(root->rchild);
                nlast = root->rchild;
            }

        }
        if ((root->lchild && !root->rchild) || is_leaf(root))
        {
            flag = 1;
        }
    }
    return 1;
}

int main(){
    Btnode* root = create_bt();
    if (is_cptbt(root))
    {
        cout << 1;
    }
    else cout << 0;
}