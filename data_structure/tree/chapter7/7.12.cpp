#include <iostream> 
#include <queue>
using namespace std;

struct Btnode
{
    char data;
    Btnode* lchild;
    Btnode* rchild;
    int absolute;
    Btnode(int v):data(v),lchild(nullptr),rchild(nullptr),absolute(0){}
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
            root->absolute = 1;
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

int max_width(Btnode* root){
    if (!root)
    {
        return 0;
    }
    queue<Btnode*> q;
    int maxw = 0;
    int curw = 0;
    Btnode *last = root,*nlast = nullptr;
    q.push(root);
    while (!q.empty())
    {
        root = q.front();
        q.pop();
        if (root)
        {
            curw++;
        }
        if (last && last == root)
        {
            if (curw > maxw)
            {
                maxw = curw;
            }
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
            curw = 0;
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
    return maxw;   
}

int main(){
    Btnode* root = create_bt();
    int res = max_width(root);
    cout << res;
    return 0;
}

