#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Btnode {
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int v):data(v),lchild(nullptr),rchild(nullptr){}
};

Btnode* build_bt(istringstream& in){
    int x;
    if (!(in >> x))
    {
        return nullptr;
    }
    Btnode* root = new Btnode(x);
    root->lchild = build_bt(in);
    root->rchild = build_bt(in);
    return root;
}

int main(){
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        
    }
    
}