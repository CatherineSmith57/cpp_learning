#include <iostream> 
#include <string>
#include <sstream>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    int absolute;
    Btnode(int v):data(v),lchild(nullptr),rchild(nullptr),absolute(0){}
};

Btnode* list[5003] = {nullptr};
int n;

Btnode* create_bt(){
    cin >> n;
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        int x,l,r;
        cin >> x >> l >> r;      
        if (!list[x])
        {
            Btnode* nn = new Btnode(x);
            list[x] = nn;
        }
        if (!list[l])
        {
            Btnode* nn = new Btnode(l);
            list[l] = nn;
        }
        if (!list[r])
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

void cal_depth1(Btnode* root,int dad_abslt){
    if (!root)
    {
        return ;
    }
    root->absolute = 1 + dad_abslt;
    cal_depth1(root->lchild,root->absolute);
    cal_depth1(root->rchild,root->absolute);
    
}

void cal_depth(Btnode* root){
    if (!root)
    {
        return;
    }
    int dad_abslt = root->absolute;
    cal_depth1(root->lchild,dad_abslt);
    cal_depth1(root->rchild,dad_abslt);
}

void print(){
    for (int i = 1; i <= n; i++)
    {
        if (list[i])
        {
            cout << list[i]->absolute << " ";
        }
    }
    if (!n)
    {
        cout << 0;
    }
    
}

int main(){
    Btnode* root = create_bt();
    cal_depth(root);
    print();
    return 0;
}

/*
3
1 2 0
2 3 0
3 0 0*/