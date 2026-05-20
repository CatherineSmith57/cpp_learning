#include <iostream> 
#include <queue>
using namespace std;

struct Btnode
{
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char v):data(v),lchild(nullptr),rchild(nullptr){}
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

void print_kids(Btnode* root){
    if (!root)
    {
        return ;
    }
    cout << root->data << " ";
    print_kids(root->lchild);
    print_kids(root->rchild);
}

void find_kids(Btnode* root){
    char val;
    cin >> val;
    queue<Btnode*> q;
    q.push(root);
    while (!q.empty())
    {
        root = q.front(); q.pop();
        if (root->data == val)
        {
            print_kids(root->lchild);
            print_kids(root->rchild);
            break;
        }
        else{
            if (root->lchild)
            {
                q.push(root->lchild);
            }
            if (root->rchild)
            {
                q.push(root->rchild);
            }
            
        }
    }
    
}

int main(){
    Btnode* root = create_bt();
    find_kids(root);
    return 0;
}

