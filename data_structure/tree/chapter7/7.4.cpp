#include <iostream>
#include <string> 
#include <sstream>
using namespace std;
struct Btnode
{
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char c):data(c),lchild(nullptr),rchild(nullptr){}
};

Btnode* build_tree(istringstream &in){
    char c;
    if (!(in >> c) || c == '#')
    {
        return nullptr;
    }
    Btnode* root = new Btnode(c);
    root->lchild = build_tree(in);
    root->rchild = build_tree(in);
    return root;
}
char res[900];
int i = 0;
void find_leaves(Btnode* root){
    if (!root->lchild && !root->rchild)
    {
        res[i++] = root->data;
        return ;
    }
    if (root->lchild)
        find_leaves(root->lchild);
    if (root->rchild)
        find_leaves(root->rchild);
}
int main(){
    string str;
    getline(cin,str);
    istringstream in(str);
    Btnode* root = build_tree(in);
    find_leaves(root);
    for (int j = i-1;j >= 0;j--)
    {
        cout << res[j] << " ";
    }
    
}