#include <iostream>
#include <string>
#include <sstream>
using namespace std;
struct Node
{
    int data;
    Node* lchild;
    Node* rchild;
    Node(int v):data(v),lchild(nullptr),rchild(nullptr){}
};

Node* build_tree(istringstream& in){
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

int find_leaves(Node* root){
    int cnt = 0;
    if (root && !root->lchild && !root->rchild)
    {
        return 1;
    }
    if (!root)
    {
        return 0;
    }
    cnt = find_leaves(root->lchild) + find_leaves(root->rchild);
    return cnt;
}

int main(){
    string tree;
    getline(cin,tree);
    istringstream in(tree);
    Node* bt = build_tree(in);
    int cnt = find_leaves(bt);
    cout << cnt;
}