#include <iostream>
#include <sstream>
#include <string>
using namespace std;
struct Btnode
{
    int data;
    //bool ltag,rtag;
    Btnode *lchild, *rchild;
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* create_bt(istringstream& in){
    int x;
    if (!(in >> x) || x == -1)
    {
        return nullptr;
    }
    Btnode* root = new Btnode(x);
    root->lchild = create_bt(in);
    root->rchild = create_bt(in);
    return root;
}
int p,q;
int depth,ancestor;//,min_d = 99999;
void LCA(Btnode* root){
    if (!root)
    {
        return ;
    }
    if (root->data > p && root->data > q)
    {
        depth++;
        LCA(root->lchild);
    }
    else if (root->data < p && root->data < q)
    {
        depth++;
        LCA(root->rchild);
    }
    else if ((p <= root->data && q >= root->data) || (p >= root->data && q <= root->data))
    {
        // if (depth < min_d)
        // {
        //     min_d = depth;
        //     ancestor = root->data;
        // }
        cout << root->data;         // updated , the value first found is what i want
    }
    
}

int main(){
    cin >> p >> q;
    cin.ignore();
    string bst;
    getline(cin,bst);
    istringstream strin(bst);
    
    Btnode* root = create_bt(strin);
    LCA(root);
    //cout << ancestor;
}
/*
2 8
6 2 0 -1 -1 4 -1 -1 8 -1 -1*/