#include <iostream>
#include <sstream>
#include <string>
using namespace std;
struct Node                 // till now i can only use child storage system
{
    int data;
    Node* lchild;
    Node* rchild;
    Node(int v):data(v),lchild(nullptr),rchild(nullptr){}
};
Node* build_tree(istringstream &in){
    int num;
    if (!(in >> num) || num == -1)
    {
        return nullptr;
    }
    Node* root = new Node(num);
    root->lchild = build_tree(in);
    root->rchild = build_tree(in);
    return root;
}
int p,q;
//（一个节点也可以是它自己的祖先）
bool is_root_LCA(Node* root,int val){
    if (!root)
    {
        return 0;   //?
    }
    else{
        if (root->data == val)
        {
            return 1;
        }
        return is_root_LCA(root->lchild,val) || is_root_LCA(root->rchild,val);
    }
    
}
int common_ancestor(Node* root){
    int LCA = -1;
    if (!root)
    {
        return LCA;
    }
    
    if (is_root_LCA(root,p)
        && is_root_LCA(root,q))
    {
        LCA = root->data;
    }
    int lLCA = common_ancestor(root->lchild);
    int rLCA = common_ancestor(root->rchild);
    if (lLCA == -1 && rLCA == -1)
    {
        return LCA;
    }
    else if (lLCA == -1)
    {
        return rLCA;
    }
    else if (rLCA == -1)
    {
        return lLCA;
    }
    else return LCA;
    
}
int main(){
    string tree;
    cin >> p >> q ;
    cin.ignore();
    getline(cin,tree);
    istringstream in(tree);
    Node* root = build_tree(in);
    cout << common_ancestor(root);
}