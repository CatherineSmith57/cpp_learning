#include <iostream>
#include <string>
#include <queue>
using namespace std;
struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* find_node(Btnode* root, int v){
    if (!root)
    {
        return nullptr;
    }
    if (root->data == v)
    {
        return root;
    }
    else {
        Btnode* getn;
        getn = find_node(root->lchild,v);
        return getn == nullptr ?  find_node(root->rchild,v) : getn;
    }
}

Btnode* build_bt(){
    int n;
    Btnode* root = nullptr;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        string f,l,r;
        cin >> f >> l >> r;
        int fd = stoi(f);
        int ld =  l == "#" ? -1 : stoi(l);
        int rd = r == "#" ? -1 : stoi(r);
        Btnode* dad = find_node(root,fd);
        Btnode* lchi = l == "#" ? nullptr : new Btnode(ld);
        Btnode* rchi = r == "#" ? nullptr : new Btnode(rd);
        if (!dad)
        {
            root = new Btnode(fd);
            root->lchild = lchi;
            root->rchild = rchi;
        }
        else{
            dad->lchild = lchi;
            dad->rchild = rchi;
        }
    }
    return root;
}

bool is_leaf(Btnode* root){
    if (!root)
    {
        return 0;
    }
    
    return !root->lchild && !root->rchild;
}
int getB1(Btnode* root){
    if (!root) return -1;
    
    if(is_leaf(root)) return 0;
    if (root->lchild)
    {
        return getB1(root->lchild) + 1;
    }
    else return getB1(root->rchild) + 1;
    

    
}

int getB2(Btnode* root){
    if (!root) return -1;

    if(is_leaf(root)) return 0;
    if (root->rchild)
    {
        return getB2(root->rchild) + 1;
    }
    else 
        return getB2(root->lchild) + 1;

    
}
void diameter(Btnode* root){
    int branch1 = 0;
    branch1 = getB1(root->lchild);
    int branch2 = 0;
    branch2 = getB2(root->rchild);
    //branch1 = branch1 == 0 ||
    cout << branch1 + branch2 + 2;//- 2;
}

int main(){
    Btnode* root = build_bt();
    diameter(root);
}