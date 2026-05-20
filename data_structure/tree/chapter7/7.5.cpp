#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Btnode{
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char c):data(c),lchild(nullptr),rchild(nullptr){}
};

bool isMirror(Btnode* t1, Btnode* t2) {
    if ((t1 && !t2) || (!t1 && t2))
    {
        return 0;
    }
    else if (!t1 && !t2)
    {
        return 1;
    }
    else if (t1 && t2)
    {
        if (t1->data != t2->data)
        {
            return 0;
        }
        if (!isMirror(t1->lchild,t2->rchild))
        {
            return 0;
        }
        if (!isMirror(t1->rchild,t2->lchild))
        {
            return 0;
        }
        else return 1;

    }
    return 1;
}

bool isSymmetric(Btnode* root) {
    if (!root) return true;    
    //return isMirror(root->lchild, root->rchild);
    if (isMirror(root->lchild, root->rchild) && isMirror(root->rchild, root->lchild))
    {
        return 1;
    }
    return 0;
}
Btnode* build_bt(istringstream &in){
    char c;
    if (!(in >> c) || c == '#')
    {
        return nullptr;
    }
    Btnode* root = new Btnode(c);
    root->lchild = build_bt(in);
    root->rchild = build_bt(in);
    return root;
}
int main(){
    string str;
    getline(cin,str);
    istringstream in(str);
    Btnode* root = build_bt(in);
    if (isSymmetric(root))
    {
        cout << "Yes";
    }
    else cout << "No";
    return 0;
}