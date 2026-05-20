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

bool is_cptbt(Btnode* root){
    queue<Btnode*> q;
    q.push(root);
    bool normal = 1;
    bool end_l = 0;
    Btnode *last = root, *nlast = nullptr;
    while (!q.empty())
    {
        root = q.front(); q.pop();
        if (!root->lchild && !root->rchild)
        {
            end_l = 1;
        }

        if (!end_l)
        {
            if ((!root->lchild && !root->rchild)
                 && (!root->lchild)
                 && ((!root->rchild) && root != last) )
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
    }
    
}

int main(){
    Btnode* root = create_bt();
    if (is_cptbt(root))
    {
        cout << 1;
    }
    else cout << 0;
}